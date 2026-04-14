#include "HumanRenderer.h"
#include "ShapeDrawer.h"
#include "gore/WoundRenderer.h"
#include "core/Constants.h"
#include "core/Types.h"
#include "math/MathUtils.h"
#include <SDL2/SDL2_gfxPrimitives.h>
#include <cmath>
#include <algorithm>

namespace sim {

// ============================================================================
// VISUAL SCALE - render body parts wider than physics for realistic look
// The physics hitbox is the "skeleton". Visual extends beyond as soft tissue.
// ============================================================================
static constexpr float VS_HEAD = 1.15f;
static constexpr float VS_NECK = 1.3f;
static constexpr float VS_TORSO = 1.12f;
static constexpr float VS_UPPER_ARM = 1.2f;
static constexpr float VS_LOWER_ARM = 1.15f;
static constexpr float VS_HAND = 1.1f;
static constexpr float VS_UPPER_LEG = 1.35f;
static constexpr float VS_LOWER_LEG = 1.25f;
static constexpr float VS_FOOT = 1.1f;

// Skin color with warmth variation
static ColorRGBA skinTone(const ColorRGBA& base, float warm, float pale) {
    return ColorRGBA(
        static_cast<uint8_t>(std::clamp(base.r + (int)(warm * 10) - (int)(pale * 6), 0, 255)),
        static_cast<uint8_t>(std::clamp(base.g + (int)(warm * 3) - (int)(pale * 5), 0, 255)),
        static_cast<uint8_t>(std::clamp(base.b - (int)(warm * 4) - (int)(pale * 3), 0, 255)),
        base.a);
}

// Helper: draw organism polygon rotated around center
static void drawOrganic(const Vec2& c, float angle, const float* xs, const float* ys, int n,
                         const ColorRGBA& col) {
    float ca = std::cos(angle), sa = std::sin(angle);
    std::vector<Sint16> vx(n), vy(n);
    for (int i = 0; i < n; ++i) {
        vx[i] = static_cast<Sint16>(c.x + xs[i] * ca - ys[i] * sa);
        vy[i] = static_cast<Sint16>(c.y + xs[i] * sa + ys[i] * ca);
    }
    ShapeDrawer::filledPolygon(vx.data(), vy.data(), n, col);
}

// Helper: outline polygon
static void drawOrganicOutline(const Vec2& c, float angle, const float* xs, const float* ys, int n,
                                const ColorRGBA& col) {
    float ca = std::cos(angle), sa = std::sin(angle);
    std::vector<Sint16> vx(n), vy(n);
    for (int i = 0; i < n; ++i) {
        vx[i] = static_cast<Sint16>(c.x + xs[i] * ca - ys[i] * sa);
        vy[i] = static_cast<Sint16>(c.y + xs[i] * sa + ys[i] * ca);
    }
    ShapeDrawer::polygon(vx.data(), vy.data(), n, col);
}

// Helper: rotated point
static Vec2 rp(const Vec2& c, float ca, float sa, float lx, float ly) {
    return Vec2(c.x + lx * ca - ly * sa, c.y + lx * sa + ly * ca);
}

// ============================================================================
// LIGHTING
// ============================================================================
ColorRGBA HumanRenderer::applyLighting(const ColorRGBA& base, float nx, float ny) const {
    float lx = m_lightDirX, ly = m_lightDirY;
    float ll = std::sqrt(lx * lx + ly * ly);
    if (ll > 0.001f) { lx /= ll; ly /= ll; }
    float ndotl = std::max(0.0f, -(nx * lx + ny * ly));
    float d = m_ambientLight + m_diffuseStrength * ndotl;
    d = clampf(d, 0.0f, 1.0f);
    float sss = std::max(0.0f, nx * lx + ny * ly) * 0.06f;
    return ColorRGBA(
        static_cast<uint8_t>(clampf(base.r * d + sss * 30, 0, 255)),
        static_cast<uint8_t>(clampf(base.g * d + sss * 12, 0, 255)),
        static_cast<uint8_t>(clampf(base.b * d + sss * 6, 0, 255)),
        base.a);
}

ColorRGBA HumanRenderer::applyAmbientOcclusion(const ColorRGBA& base, float ao) const {
    float f = 1.0f - ao * 0.3f;
    return ColorRGBA(static_cast<uint8_t>(base.r * f), static_cast<uint8_t>(base.g * f),
                     static_cast<uint8_t>(base.b * f), base.a);
}

// ============================================================================
// SKIN COLOR
// ============================================================================
ColorRGBA HumanRenderer::getSkinColor(const BodyPart& part) const {
    ColorRGBA base = Colors::Skin;
    float bruise = part.getBruiseLevel();
    if (bruise > 0.0f) {
        ColorRGBA bc = (bruise < 0.4f) ? ColorRGBA(200, 100, 100, 220) :
            ColorRGBA::lerp(Colors::Bruise, Colors::DeepBruise, (bruise - 0.4f) / 0.6f);
        base = ColorRGBA::lerp(base, bc, bruise * 0.7f);
    }
    float sw = part.getSwelling();
    if (sw > 0.0f) {
        base.r = static_cast<uint8_t>(std::min(255, base.r + (int)(sw * 30)));
        base.g = static_cast<uint8_t>(std::max(0, base.g - (int)(sw * 8)));
    }
    if (part.isFractured()) base = ColorRGBA::lerp(base, ColorRGBA(220, 210, 200, 255), 0.1f);
    return base;
}

// ============================================================================
// SHADOW
// ============================================================================
void HumanRenderer::renderShadow(SDL_Renderer* renderer, const BodyPart& part) {
    Vec2 p = part.getPosition();
    float w = part.getWidth() * PIXELS_PER_METER;
    float h = part.getHeight() * PIXELS_PER_METER;
    if (part.isCircle()) {
        ShapeDrawer::filledCircle(static_cast<int>(p.x + 3), static_cast<int>(p.y + 4),
                                   static_cast<int>(w / 2 + 1), ColorRGBA(0, 0, 0, 18));
    } else {
        ShapeDrawer::filledRotatedRect(p.x + 3, p.y + 4, w + 2, h + 2, part.getAngle(),
                                        ColorRGBA(0, 0, 0, 16));
    }
}

void HumanRenderer::renderSweatDrops(SDL_Renderer* renderer, const Vec2& pos, float intensity) {
    if (intensity < 0.1f) return;
    int c = static_cast<int>(intensity * 5);
    for (int i = 0; i < c; ++i) {
        ShapeDrawer::filledCircle(static_cast<int>(pos.x + randomFloat(-8, 8)),
                                   static_cast<int>(pos.y + randomFloat(-5, 10)), 1,
                                   ColorRGBA(180, 200, 220, static_cast<uint8_t>(intensity * 100)));
    }
}

// ============================================================================
// MAIN RENDER
// ============================================================================
void HumanRenderer::render(SDL_Renderer* renderer, const Ragdoll& ragdoll,
                             const DamageSystem& damageSystem,
                             const BehaviorSystem::FacialExpression& expression,
                             EmotionalState emotionalState) {
    // Shadows
    for (const auto& part : ragdoll.getBodyParts())
        if (part) renderShadow(renderer, *part);

    // Connectors (fill gaps)
    renderConnectors(renderer, ragdoll);

    // Back limbs (left side drawn first, behind torso)
    auto draw = [&](BodyPartType t, auto fn) {
        auto* p = ragdoll.getBodyPart(t);
        if (p) (this->*fn)(renderer, *p);
    };

    draw(BodyPartType::UpperArmLeft, &HumanRenderer::renderUpperArm);
    draw(BodyPartType::LowerArmLeft, &HumanRenderer::renderLowerArm);
    draw(BodyPartType::HandLeft, &HumanRenderer::renderHand);
    draw(BodyPartType::UpperLegLeft, &HumanRenderer::renderUpperLeg);
    draw(BodyPartType::LowerLegLeft, &HumanRenderer::renderLowerLeg);
    draw(BodyPartType::FootLeft, &HumanRenderer::renderFoot);

    // Torso
    auto* lt = ragdoll.getBodyPart(BodyPartType::LowerTorso);
    auto* ut = ragdoll.getBodyPart(BodyPartType::UpperTorso);
    if (lt) renderTorso(renderer, *lt, false);
    if (ut) renderTorso(renderer, *ut, true);

    // Front limbs
    draw(BodyPartType::UpperArmRight, &HumanRenderer::renderUpperArm);
    draw(BodyPartType::LowerArmRight, &HumanRenderer::renderLowerArm);
    draw(BodyPartType::HandRight, &HumanRenderer::renderHand);
    draw(BodyPartType::UpperLegRight, &HumanRenderer::renderUpperLeg);
    draw(BodyPartType::LowerLegRight, &HumanRenderer::renderLowerLeg);
    draw(BodyPartType::FootRight, &HumanRenderer::renderFoot);

    // Neck
    draw(BodyPartType::Neck, &HumanRenderer::renderNeck);

    // Head
    auto* head = ragdoll.getBodyPart(BodyPartType::Head);
    if (head) renderHead(renderer, *head, damageSystem, expression, emotionalState);
}

// ============================================================================
// BODY PART BASE (generic fallback)
// ============================================================================
void HumanRenderer::renderBodyPartBase(SDL_Renderer* renderer, const BodyPart& part,
                                         const ColorRGBA& baseColor) {
    Vec2 pos = part.getPosition();
    float a = part.getAngle();
    float w = part.getWidth() * PIXELS_PER_METER;
    float h = part.getHeight() * PIXELS_PER_METER;
    if (part.isCircle()) {
        ShapeDrawer::filledCircle(static_cast<int>(pos.x), static_cast<int>(pos.y),
                                   static_cast<int>(w / 2), baseColor);
    } else {
        ShapeDrawer::filledRotatedRect(pos.x, pos.y, w, h, a, baseColor);
    }
}

// ============================================================================
// HEAD
// ============================================================================
void HumanRenderer::renderHead(SDL_Renderer* renderer, const BodyPart& head,
                                 const DamageSystem& damageSystem,
                                 const BehaviorSystem::FacialExpression& expression,
                                 EmotionalState emotionalState) {
    ColorRGBA skin = getSkinColor(head);
    Vec2 pos = head.getPosition();
    float a = head.getAngle();
    float swell = 1.0f + head.getSwelling() * 0.15f;
    int R = static_cast<int>(head.getWidth() * PIXELS_PER_METER / 2.0f * VS_HEAD * swell);
    int cx = static_cast<int>(pos.x), cy = static_cast<int>(pos.y);
    float ca = std::cos(a), sa = std::sin(a);

    auto rot = [&](float lx, float ly) -> Vec2 { return rp(pos, ca, sa, lx, ly); };

    // Hair behind head
    int hairR = R + 4;
    Vec2 hairC = rot(0, -R * 0.15f);
    ShapeDrawer::filledCircle(static_cast<int>(hairC.x), static_cast<int>(hairC.y), hairR, Colors::Hair);
    // Hair top volume
    ShapeDrawer::filledEllipse(static_cast<int>(hairC.x), static_cast<int>(hairC.y) - 2,
                                hairR, static_cast<int>(hairR * 0.6f), Colors::Hair);
    // Hair texture
    for (int i = 0; i < 8; ++i) {
        float ha = (float)i / 8.0f * 3.0f - 0.3f;
        Vec2 h1 = rot(std::cos(ha) * R * 0.4f, std::sin(ha) * R * 0.4f - R * 0.5f);
        Vec2 h2 = rot(std::cos(ha) * hairR * 0.9f, std::sin(ha) * hairR * 0.85f - R * 0.3f);
        ShapeDrawer::line(static_cast<int>(h1.x), static_cast<int>(h1.y),
                          static_cast<int>(h2.x), static_cast<int>(h2.y),
                          ColorRGBA(Colors::Hair.r - 12, Colors::Hair.g - 8, Colors::Hair.b - 4, 80));
    }

    // Skull shape - main head
    ColorRGBA litSkin = applyLighting(skin, -sa * 0.5f, -0.5f);
    // Back skull
    ShapeDrawer::filledCircle(cx - static_cast<int>(sa * 1), cy - static_cast<int>(ca * 1),
                               R + 1, ColorRGBA(litSkin.r - 3, litSkin.g - 3, litSkin.b - 2, litSkin.a));
    // Main sphere
    ShapeDrawer::filledCircle(cx, cy, R, litSkin);

    // Jaw (wider lower face)
    Vec2 jaw = rot(0, R * 0.3f);
    ShapeDrawer::filledEllipse(static_cast<int>(jaw.x), static_cast<int>(jaw.y),
                                static_cast<int>(R * 0.82f), static_cast<int>(R * 0.5f), litSkin);
    // Chin
    Vec2 chin = rot(0, R * 0.78f);
    ShapeDrawer::filledCircle(static_cast<int>(chin.x), static_cast<int>(chin.y),
                               static_cast<int>(R * 0.32f), skinTone(litSkin, 0.3f, 0));

    // Ears
    for (int s = -1; s <= 1; s += 2) {
        Vec2 ear = rot(s * (R + 1), R * 0.05f);
        int ex = static_cast<int>(ear.x), ey = static_cast<int>(ear.y);
        int ew = std::max(2, static_cast<int>(R * 0.18f));
        int eh = std::max(3, static_cast<int>(R * 0.3f));
        ColorRGBA earC = applyAmbientOcclusion(skin, 0.15f);
        ShapeDrawer::filledEllipse(ex, ey, ew, eh, earC);
        ShapeDrawer::ellipse(ex, ey, ew - 1, eh - 1,
                             ColorRGBA(earC.r - 12, earC.g - 10, earC.b - 6, 70));
        // Ear canal
        ShapeDrawer::filledCircle(ex - s, ey + 1, std::max(1, ew / 3),
                                   ColorRGBA(skin.r - 30, skin.g - 25, skin.b - 18, 100));
        // Earlobe
        Vec2 lobe = rot(s * (R + 1), R * 0.22f);
        ShapeDrawer::filledCircle(static_cast<int>(lobe.x), static_cast<int>(lobe.y),
                                   std::max(1, static_cast<int>(R * 0.08f)),
                                   skinTone(earC, 0.6f, 0));
    }

    // Cheeks
    for (int s = -1; s <= 1; s += 2) {
        Vec2 cheek = rot(s * R * 0.55f, R * 0.08f);
        ShapeDrawer::filledCircle(static_cast<int>(cheek.x), static_cast<int>(cheek.y),
                                   static_cast<int>(R * 0.2f),
                                   ColorRGBA(litSkin.r + 3, litSkin.g, litSkin.b - 2, 30));
    }

    // Jawline shadows
    for (int s = -1; s <= 1; s += 2) {
        Vec2 j1 = rot(s * R * 0.78f, 0);
        Vec2 j2 = rot(s * R * 0.6f, R * 0.5f);
        Vec2 j3 = rot(s * R * 0.3f, R * 0.72f);
        ShapeDrawer::line(static_cast<int>(j1.x), static_cast<int>(j1.y),
                          static_cast<int>(j2.x), static_cast<int>(j2.y),
                          ColorRGBA(Colors::SkinShadow.r, Colors::SkinShadow.g, Colors::SkinShadow.b, 28));
        ShapeDrawer::line(static_cast<int>(j2.x), static_cast<int>(j2.y),
                          static_cast<int>(j3.x), static_cast<int>(j3.y),
                          ColorRGBA(Colors::SkinShadow.r, Colors::SkinShadow.g, Colors::SkinShadow.b, 22));
    }

    // Forehead highlight
    Vec2 fhl = rot(-R * 0.12f, -R * 0.4f);
    ShapeDrawer::filledEllipse(static_cast<int>(fhl.x), static_cast<int>(fhl.y),
                                static_cast<int>(R * 0.35f), static_cast<int>(R * 0.15f),
                                ColorRGBA(255, 248, 240, 35));

    // Temples
    for (int s = -1; s <= 1; s += 2) {
        Vec2 t = rot(s * R * 0.82f, -R * 0.12f);
        ShapeDrawer::filledCircle(static_cast<int>(t.x), static_cast<int>(t.y),
                                   static_cast<int>(R * 0.12f),
                                   ColorRGBA(litSkin.r - 4, litSkin.g - 3, litSkin.b - 2, 35));
    }

    // Draw face
    float headHP = damageSystem.getHealth(BodyPartType::Head).getHealthPercent();
    renderFace(renderer, pos, static_cast<float>(R), a, 1.0f - headHP, expression, emotionalState);

    // Specular rim
    ShapeDrawer::circle(cx, cy, R, ColorRGBA(255, 248, 240, 10));

    // Sweat if stressed
    if (emotionalState >= EmotionalState::Afraid) renderSweatDrops(renderer, pos, 0.4f);

    renderWounds(renderer, head);
}

// ============================================================================
// FACE
// ============================================================================
void HumanRenderer::renderFace(SDL_Renderer* renderer, const Vec2& hc,
                                 float R, float angle, float dmg,
                                 const BehaviorSystem::FacialExpression& expr,
                                 EmotionalState emo) {
    float ca = std::cos(angle), sa = std::sin(angle);
    auto rot = [&](float lx, float ly) -> Vec2 { return rp(hc, ca, sa, lx, ly); };
    float s = R / 8.5f; // Scale unit

    float eyeSpacing = 3.2f * s;
    float eyeY = -1.0f * s;
    float eyeW = 2.4f * s;
    float eyeH = 1.6f * s * expr.eyeOpenness;
    eyeH = std::max(0.0f, eyeH);

    // ---- EYES ----
    for (int side = -1; side <= 1; side += 2) {
        Vec2 ep = rot(side * eyeSpacing, eyeY);
        int ex = static_cast<int>(ep.x), ey = static_cast<int>(ep.y);

        if (expr.eyeOpenness < 0.05f) {
            // Closed
            Vec2 eL = rot(side * eyeSpacing - eyeW * 0.8f, eyeY);
            Vec2 eR = rot(side * eyeSpacing + eyeW * 0.8f, eyeY);
            ShapeDrawer::thickLine(static_cast<int>(eL.x), static_cast<int>(eL.y),
                                    static_cast<int>(eR.x), static_cast<int>(eR.y), 2, Colors::SkinShadow);
            continue;
        }

        // Socket shadow
        ShapeDrawer::filledEllipse(ex, ey, static_cast<int>(eyeW + 2),
                                    static_cast<int>(std::max(1.0f, eyeH + 2)),
                                    ColorRGBA(Colors::SkinShadow.r, Colors::SkinShadow.g, Colors::SkinShadow.b, 30));
        // Sclera
        ShapeDrawer::filledEllipse(ex, ey, static_cast<int>(eyeW),
                                    static_cast<int>(std::max(1.0f, eyeH)), Colors::EyeWhite);

        // Bloodshot veins if damaged
        if (dmg > 0.3f) {
            for (int v = 0; v < 2; ++v) {
                float va = v * 1.5f + side;
                Vec2 v1 = rot(side * eyeSpacing + std::cos(va) * eyeW * 0.3f, eyeY + std::sin(va) * eyeH * 0.3f);
                Vec2 v2 = rot(side * eyeSpacing + std::cos(va) * eyeW * 0.8f, eyeY + std::sin(va) * eyeH * 0.6f);
                ShapeDrawer::line(static_cast<int>(v1.x), static_cast<int>(v1.y),
                                  static_cast<int>(v2.x), static_cast<int>(v2.y),
                                  ColorRGBA(200, 80, 80, static_cast<uint8_t>(dmg * 50)));
            }
        }

        // Iris
        float irisR = 1.5f * s;
        float pupilR = (emo == EmotionalState::Dead) ? 1.4f * s : 1.0f * s;
        if (emo == EmotionalState::Panicked || emo == EmotionalState::Afraid) pupilR *= 1.3f;

        ColorRGBA irisC = (emo == EmotionalState::Dead) ? ColorRGBA(100, 110, 120, 200) : Colors::Iris;
        ShapeDrawer::filledCircle(ex, ey, static_cast<int>(irisR), irisC);
        // Limbal ring
        ShapeDrawer::circle(ex, ey, static_cast<int>(irisR),
                           ColorRGBA(irisC.r - 25, irisC.g - 15, irisC.b - 8, 100));
        // Pupil
        ShapeDrawer::filledCircle(ex, ey, static_cast<int>(pupilR), Colors::Pupil);
        // Catchlight
        if (emo != EmotionalState::Dead) {
            ShapeDrawer::filledCircle(ex - static_cast<int>(0.6f * s), ey - static_cast<int>(0.4f * s),
                                       std::max(1, static_cast<int>(0.5f * s)),
                                       ColorRGBA(255, 255, 255, 210));
        }

        // Eyelid
        if (expr.eyeOpenness < 0.8f) {
            float lidH = (1.0f - expr.eyeOpenness) * eyeH * 0.7f;
            ShapeDrawer::filledEllipse(ex, ey - static_cast<int>(lidH * 0.2f),
                static_cast<int>(eyeW + 1), static_cast<int>(std::max(1.0f, lidH)),
                ColorRGBA(Colors::Skin.r, Colors::Skin.g, Colors::Skin.b,
                          static_cast<uint8_t>((1.0f - expr.eyeOpenness) * 220)));
        }

        // Eyelid crease
        Vec2 crL = rot(side * eyeSpacing - eyeW * 0.7f, eyeY - eyeH * 0.65f);
        Vec2 crR = rot(side * eyeSpacing + eyeW * 0.7f, eyeY - eyeH * 0.55f);
        ShapeDrawer::line(static_cast<int>(crL.x), static_cast<int>(crL.y),
                          static_cast<int>(crR.x), static_cast<int>(crR.y),
                          ColorRGBA(Colors::SkinShadow.r, Colors::SkinShadow.g, Colors::SkinShadow.b, 35));

        // Under-eye
        Vec2 ue = rot(side * eyeSpacing, eyeY + eyeH * 0.5f);
        ShapeDrawer::filledEllipse(static_cast<int>(ue.x), static_cast<int>(ue.y),
                                    static_cast<int>(eyeW * 0.7f), static_cast<int>(s * 0.25f),
                                    ColorRGBA(Colors::SkinShadow.r - 8, Colors::SkinShadow.g - 10,
                                              Colors::SkinShadow.b - 4, 18));

        // Tears
        if (expr.isCrying) {
            Vec2 ts = rot(side * eyeSpacing, eyeY + eyeH * 0.6f);
            Vec2 te = rot(side * eyeSpacing + side * 0.4f * s, eyeY + 5.0f * s);
            ShapeDrawer::thickLine(static_cast<int>(ts.x), static_cast<int>(ts.y),
                                    static_cast<int>(te.x), static_cast<int>(te.y),
                                    1, ColorRGBA(180, 210, 240, 130));
        }
    }

    // ---- EYEBROWS ----
    for (int side = -1; side <= 1; side += 2) {
        float browY = eyeY - 2.8f * s;
        float innerOff = expr.browAngle * 1.2f * s;
        float outerOff = -expr.browAngle * 0.6f * s;
        int thick = expr.isGrimacing ? 3 : 2;

        Vec2 b1 = rot(side * (eyeSpacing - 2.0f * s), browY - innerOff);
        Vec2 b2 = rot(side * (eyeSpacing), browY - innerOff * 0.6f - 0.2f * s);
        Vec2 b3 = rot(side * (eyeSpacing + 2.2f * s), browY - outerOff);
        ShapeDrawer::thickLine(static_cast<int>(b1.x), static_cast<int>(b1.y),
                                static_cast<int>(b2.x), static_cast<int>(b2.y), thick, Colors::Hair);
        ShapeDrawer::thickLine(static_cast<int>(b2.x), static_cast<int>(b2.y),
                                static_cast<int>(b3.x), static_cast<int>(b3.y),
                                std::max(1, thick - 1),
                                ColorRGBA(Colors::Hair.r, Colors::Hair.g, Colors::Hair.b, 160));
    }

    // Worry lines
    if (expr.browAngle > 0.3f) {
        for (int i = 0; i < 2; ++i) {
            float ly = eyeY - (4.0f + i * 0.8f) * s;
            Vec2 lL = rot(-2.5f * s, ly);
            Vec2 lR = rot(2.5f * s, ly);
            ShapeDrawer::line(static_cast<int>(lL.x), static_cast<int>(lL.y),
                              static_cast<int>(lR.x), static_cast<int>(lR.y),
                              ColorRGBA(Colors::SkinShadow.r, Colors::SkinShadow.g, Colors::SkinShadow.b, 35));
        }
    }

    // ---- NOSE ----
    Vec2 nTip = rot(0, 2.2f * s);
    // Bridge shadows
    for (int side = -1; side <= 1; side += 2) {
        Vec2 bs = rot(side * 0.5f * s, -0.5f * s);
        Vec2 be = rot(side * 0.55f * s, 1.5f * s);
        ShapeDrawer::line(static_cast<int>(bs.x), static_cast<int>(bs.y),
                          static_cast<int>(be.x), static_cast<int>(be.y),
                          ColorRGBA(Colors::SkinShadow.r, Colors::SkinShadow.g, Colors::SkinShadow.b, 35));
    }
    // Bridge highlight
    Vec2 bh1 = rot(0, -0.3f * s), bh2 = rot(0, 1.3f * s);
    ShapeDrawer::line(static_cast<int>(bh1.x), static_cast<int>(bh1.y),
                      static_cast<int>(bh2.x), static_cast<int>(bh2.y),
                      ColorRGBA(255, 248, 240, 30));
    // Nose tip
    ShapeDrawer::filledCircle(static_cast<int>(nTip.x), static_cast<int>(nTip.y),
                               static_cast<int>(0.8f * s),
                               ColorRGBA(Colors::Skin.r, Colors::Skin.g, Colors::Skin.b, 50));
    // Nostrils
    for (int side = -1; side <= 1; side += 2) {
        Vec2 nos = rot(side * 0.8f * s, 2.5f * s);
        ShapeDrawer::filledEllipse(static_cast<int>(nos.x), static_cast<int>(nos.y),
                                    std::max(1, static_cast<int>(0.4f * s)),
                                    std::max(1, static_cast<int>(0.3f * s)),
                                    ColorRGBA(Colors::SkinShadow.r - 15, Colors::SkinShadow.g - 12,
                                              Colors::SkinShadow.b - 8, 90));
    }
    // Broken nose
    if (dmg > 0.6f) {
        ShapeDrawer::filledCircle(static_cast<int>(nTip.x) + 1, static_cast<int>(nTip.y),
                                   static_cast<int>(0.6f * s),
                                   ColorRGBA(180, 60, 60, static_cast<uint8_t>(dmg * 120)));
    }

    // Nasolabial folds
    for (int side = -1; side <= 1; side += 2) {
        Vec2 nl1 = rot(side * R * 0.28f, R * 0.15f);
        Vec2 nl2 = rot(side * R * 0.2f, R * 0.5f);
        ShapeDrawer::line(static_cast<int>(nl1.x), static_cast<int>(nl1.y),
                          static_cast<int>(nl2.x), static_cast<int>(nl2.y),
                          ColorRGBA(Colors::SkinShadow.r, Colors::SkinShadow.g, Colors::SkinShadow.b, 18));
    }

    // ---- MOUTH ----
    float mY = 4.0f * s;
    float mW = 2.2f * s;
    float mOpen = expr.mouthOpenness;

    if (mOpen < 0.05f) {
        // Closed - lip line with curve
        Vec2 mL = rot(-mW, mY + expr.mouthCurve * 0.5f * s);
        Vec2 mC = rot(0, mY);
        Vec2 mR = rot(mW, mY + expr.mouthCurve * 0.5f * s);
        ShapeDrawer::line(static_cast<int>(mL.x), static_cast<int>(mL.y),
                          static_cast<int>(mC.x), static_cast<int>(mC.y), Colors::Lip);
        ShapeDrawer::line(static_cast<int>(mC.x), static_cast<int>(mC.y),
                          static_cast<int>(mR.x), static_cast<int>(mR.y), Colors::Lip);
        // Lower lip
        Vec2 llC = rot(0, mY + 0.5f * s);
        ShapeDrawer::line(static_cast<int>(mL.x), static_cast<int>(mL.y),
                          static_cast<int>(llC.x), static_cast<int>(llC.y),
                          ColorRGBA(Colors::Lip.r - 8, Colors::Lip.g - 6, Colors::Lip.b - 4, 160));
        ShapeDrawer::line(static_cast<int>(llC.x), static_cast<int>(llC.y),
                          static_cast<int>(mR.x), static_cast<int>(mR.y),
                          ColorRGBA(Colors::Lip.r - 8, Colors::Lip.g - 6, Colors::Lip.b - 4, 160));
    } else {
        // Open mouth
        Vec2 mc = rot(0, mY + 0.3f * s);
        int mx = static_cast<int>(mc.x), my = static_cast<int>(mc.y);
        float openH = mOpen * 2.5f * s;
        // Dark interior
        ShapeDrawer::filledEllipse(mx, my, static_cast<int>(mW * 0.8f),
                                    static_cast<int>(std::max(1.0f, openH)), ColorRGBA(30, 10, 10, 230));
        // Teeth
        if (mOpen > 0.2f) {
            int teethY = my - static_cast<int>(openH * 0.3f);
            ShapeDrawer::filledEllipse(mx, teethY, static_cast<int>(mW * 0.6f),
                                        static_cast<int>(std::max(1.0f, openH * 0.2f)),
                                        ColorRGBA(240, 235, 225, 200));
            if (expr.teethClenched) {
                ShapeDrawer::filledEllipse(mx, my, static_cast<int>(mW * 0.65f),
                                            static_cast<int>(openH * 0.35f), ColorRGBA(235, 230, 220, 210));
                ShapeDrawer::line(mx - static_cast<int>(mW * 0.55f), my,
                                  mx + static_cast<int>(mW * 0.55f), my,
                                  ColorRGBA(200, 195, 185, 150));
            }
        }
        // Tongue
        if (mOpen > 0.4f) {
            ShapeDrawer::filledEllipse(mx, my + static_cast<int>(openH * 0.1f),
                static_cast<int>(mW * 0.4f), static_cast<int>(openH * 0.25f),
                ColorRGBA(190, 90, 90, 180));
        }
        // Lip outline
        ColorRGBA lipC = Colors::Lip;
        if (dmg > 0.3f) lipC = ColorRGBA::lerp(lipC, Colors::Blood, dmg * 0.4f);
        ShapeDrawer::ellipse(mx, my, static_cast<int>(mW * 0.85f),
                             static_cast<int>(std::max(1.0f, openH + 1)), lipC);
    }

    // Blood from mouth
    if (dmg > 0.4f) {
        Vec2 bs = rot(0.2f * s, mY + 1.5f * s);
        Vec2 be = rot(0.3f * s, mY + 3.0f * s * dmg);
        ShapeDrawer::thickLine(static_cast<int>(bs.x), static_cast<int>(bs.y),
                                static_cast<int>(be.x), static_cast<int>(be.y), 1, Colors::Blood);
    }
}

// ============================================================================
// NECK
// ============================================================================
void HumanRenderer::renderNeck(SDL_Renderer* renderer, const BodyPart& neck) {
    ColorRGBA skin = getSkinColor(neck);
    Vec2 pos = neck.getPosition();
    float a = neck.getAngle();
    float w = neck.getWidth() * PIXELS_PER_METER * VS_NECK;
    float h = neck.getHeight() * PIXELS_PER_METER;
    float ca = std::cos(a), sa = std::sin(a);
    float hh = h / 2.0f;

    auto rot = [&](float lx, float ly) -> Vec2 { return rp(pos, ca, sa, lx, ly); };

    // Trapezoid wider at bottom
    const int N = 8;
    float topW = w * 0.85f, botW = w * 1.2f;
    float xo[N] = {-topW/2, 0, topW/2, botW/2, botW/3, 0, -botW/3, -botW/2};
    float yo[N] = {-hh, -hh, -hh, hh, hh, hh, hh, hh};

    ColorRGBA litSkin = applyLighting(applyAmbientOcclusion(skin, 0.12f), -sa, -ca);
    drawOrganic(pos, a, xo, yo, N, litSkin);

    // SCM muscles
    for (int s = -1; s <= 1; s += 2) {
        Vec2 t = rot(s * w * 0.12f, -hh * 0.8f);
        Vec2 b = rot(s * w * 0.4f, hh * 0.8f);
        ShapeDrawer::line(static_cast<int>(t.x), static_cast<int>(t.y),
                          static_cast<int>(b.x), static_cast<int>(b.y),
                          ColorRGBA(Colors::SkinShadow.r, Colors::SkinShadow.g, Colors::SkinShadow.b, 28));
    }

    // Adam's apple
    Vec2 adam = rot(0, -hh * 0.05f);
    ShapeDrawer::filledEllipse(static_cast<int>(adam.x), static_cast<int>(adam.y),
                                std::max(1, static_cast<int>(w * 0.1f)),
                                std::max(1, static_cast<int>(w * 0.15f)),
                                ColorRGBA(skin.r - 4, skin.g - 4, skin.b - 2, 45));

    renderWounds(renderer, neck);
}

// ============================================================================
// TORSO
// ============================================================================
void HumanRenderer::renderTorso(SDL_Renderer* renderer, const BodyPart& part, bool isUpper) {
    ColorRGBA skin = getSkinColor(part);
    Vec2 pos = part.getPosition();
    float a = part.getAngle();
    float w = part.getWidth() * PIXELS_PER_METER * VS_TORSO;
    float h = part.getHeight() * PIXELS_PER_METER;
    float swell = 1.0f + part.getSwelling() * 0.12f;
    w *= swell; h *= swell;
    float ca = std::cos(a), sa = std::sin(a);
    float hh = h / 2.0f;

    auto rot = [&](float lx, float ly) -> Vec2 { return rp(pos, ca, sa, lx, ly); };

    float topW, midW, botW;
    if (isUpper) {
        topW = w * 0.78f; midW = w; botW = w * 0.82f;
    } else {
        topW = w * 0.82f; midW = w * 0.92f; botW = w * 0.98f;
    }

    // 12-point organic torso
    const int N = 12;
    float xo[N] = {
        -topW/2, 0, topW/2,
        midW/2, midW/2*0.96f, botW/2,
        botW/3, -botW/3,
        -botW/2, -midW/2*0.96f, -midW/2, -topW/2
    };
    float yo[N] = {
        -hh, -hh, -hh,
        -hh*0.2f, hh*0.2f, hh,
        hh, hh,
        hh, hh*0.2f, -hh*0.2f, -hh
    };

    ColorRGBA litSkin = applyLighting(skin, -sa * 0.3f, -ca * 0.7f);
    drawOrganic(pos, a, xo, yo, N, litSkin);

    // Side shadow for 3D depth
    {
        float sx[4] = {midW*0.2f, midW*0.48f, botW*0.46f, midW*0.15f};
        float sy[4] = {-hh*0.8f, -hh*0.15f, hh*0.8f, hh*0.8f};
        drawOrganic(pos, a, sx, sy, 4, ColorRGBA(0, 0, 0, 14));
    }

    // Side highlight
    {
        float hx[4] = {-midW*0.46f, -midW*0.3f, -botW*0.25f, -botW*0.44f};
        float hy[4] = {-hh*0.6f, -hh*0.5f, hh*0.6f, hh*0.5f};
        drawOrganic(pos, a, hx, hy, 4, ColorRGBA(255, 248, 240, static_cast<uint8_t>(m_specularStrength * 35)));
    }

    if (isUpper) {
        // Collarbones
        for (int s = -1; s <= 1; s += 2) {
            Vec2 c1 = rot(0, -hh * 0.85f);
            Vec2 c2 = rot(s * topW * 0.45f, -hh * 0.68f);
            ShapeDrawer::thickLine(static_cast<int>(c1.x), static_cast<int>(c1.y),
                                    static_cast<int>(c2.x), static_cast<int>(c2.y), 1,
                                    ColorRGBA(Colors::SkinShadow.r, Colors::SkinShadow.g, Colors::SkinShadow.b, 40));
        }

        // Pectorals
        for (int s = -1; s <= 1; s += 2) {
            Vec2 p1 = rot(s * w * 0.06f, -hh * 0.6f);
            Vec2 p2 = rot(s * w * 0.38f, -hh * 0.4f);
            Vec2 p3 = rot(s * w * 0.38f, -hh * 0.05f);
            Vec2 p4 = rot(s * w * 0.08f, -hh * 0.08f);
            ShapeDrawer::line(static_cast<int>(p1.x), static_cast<int>(p1.y),
                              static_cast<int>(p2.x), static_cast<int>(p2.y),
                              ColorRGBA(Colors::SkinShadow.r, Colors::SkinShadow.g, Colors::SkinShadow.b, 22));
            ShapeDrawer::line(static_cast<int>(p2.x), static_cast<int>(p2.y),
                              static_cast<int>(p3.x), static_cast<int>(p3.y),
                              ColorRGBA(Colors::SkinShadow.r, Colors::SkinShadow.g, Colors::SkinShadow.b, 18));
            ShapeDrawer::line(static_cast<int>(p3.x), static_cast<int>(p3.y),
                              static_cast<int>(p4.x), static_cast<int>(p4.y),
                              ColorRGBA(Colors::SkinShadow.r, Colors::SkinShadow.g, Colors::SkinShadow.b, 22));
        }

        // Sternum
        Vec2 st1 = rot(0, -hh * 0.55f);
        Vec2 st2 = rot(0, hh * 0.2f);
        ShapeDrawer::line(static_cast<int>(st1.x), static_cast<int>(st1.y),
                          static_cast<int>(st2.x), static_cast<int>(st2.y),
                          ColorRGBA(Colors::SkinShadow.r, Colors::SkinShadow.g, Colors::SkinShadow.b, 20));

        // Nipples
        for (int s = -1; s <= 1; s += 2) {
            Vec2 np = rot(s * w * 0.22f, hh * 0.1f);
            ShapeDrawer::filledCircle(static_cast<int>(np.x), static_cast<int>(np.y), 2,
                                       ColorRGBA(195, 145, 130, 120));
        }

        // Ribs (subtle)
        for (int i = 0; i < 3; ++i) {
            float ry = -hh * 0.15f + i * hh * 0.3f;
            for (int s = -1; s <= 1; s += 2) {
                Vec2 ri = rot(s * w * 0.08f, ry);
                Vec2 ro = rot(s * w * 0.38f, ry + hh * 0.04f);
                ShapeDrawer::line(static_cast<int>(ri.x), static_cast<int>(ri.y),
                                  static_cast<int>(ro.x), static_cast<int>(ro.y),
                                  ColorRGBA(Colors::SkinShadow.r, Colors::SkinShadow.g, Colors::SkinShadow.b, 10));
            }
        }
    } else {
        // Lower torso: abs + navel

        // Linea alba
        Vec2 la1 = rot(0, -hh * 0.7f);
        Vec2 la2 = rot(0, hh * 0.5f);
        ShapeDrawer::line(static_cast<int>(la1.x), static_cast<int>(la1.y),
                          static_cast<int>(la2.x), static_cast<int>(la2.y),
                          ColorRGBA(Colors::SkinShadow.r, Colors::SkinShadow.g, Colors::SkinShadow.b, 20));

        // Ab segments
        for (int r = 0; r < 3; ++r) {
            float ay = -hh * 0.45f + r * hh * 0.35f;
            Vec2 aL = rot(-w * 0.25f, ay);
            Vec2 aR = rot(w * 0.25f, ay);
            ShapeDrawer::line(static_cast<int>(aL.x), static_cast<int>(aL.y),
                              static_cast<int>(aR.x), static_cast<int>(aR.y),
                              ColorRGBA(Colors::SkinShadow.r, Colors::SkinShadow.g, Colors::SkinShadow.b, 14));
        }

        // Obliques (V-line)
        for (int s = -1; s <= 1; s += 2) {
            Vec2 o1 = rot(s * w * 0.32f, -hh * 0.2f);
            Vec2 o2 = rot(s * w * 0.18f, hh * 0.6f);
            ShapeDrawer::line(static_cast<int>(o1.x), static_cast<int>(o1.y),
                              static_cast<int>(o2.x), static_cast<int>(o2.y),
                              ColorRGBA(Colors::SkinShadow.r, Colors::SkinShadow.g, Colors::SkinShadow.b, 16));
        }

        // Navel
        Vec2 nv = rot(0, -hh * 0.1f);
        ShapeDrawer::filledEllipse(static_cast<int>(nv.x), static_cast<int>(nv.y),
                                    2, 3, ColorRGBA(Colors::SkinShadow.r - 8, Colors::SkinShadow.g - 6,
                                                     Colors::SkinShadow.b - 4, 70));

        // Hip bones
        for (int s = -1; s <= 1; s += 2) {
            Vec2 h1 = rot(s * w * 0.15f, hh * 0.2f);
            Vec2 h2 = rot(s * w * 0.4f, hh * 0.65f);
            ShapeDrawer::line(static_cast<int>(h1.x), static_cast<int>(h1.y),
                              static_cast<int>(h2.x), static_cast<int>(h2.y),
                              ColorRGBA(Colors::SkinShadow.r, Colors::SkinShadow.g, Colors::SkinShadow.b, 18));
        }
    }

    // Outline
    ColorRGBA outline(std::max(0, skin.r - 25), std::max(0, skin.g - 25),
                      std::max(0, skin.b - 25), 45);
    drawOrganicOutline(pos, a, xo, yo, N, outline);

    renderWounds(renderer, part);
}

// ============================================================================
// UPPER ARM
// ============================================================================
void HumanRenderer::renderUpperArm(SDL_Renderer* renderer, const BodyPart& part) {
    ColorRGBA skin = getSkinColor(part);
    Vec2 pos = part.getPosition();
    float a = part.getAngle();
    float w = part.getWidth() * PIXELS_PER_METER * VS_UPPER_ARM;
    float h = part.getHeight() * PIXELS_PER_METER;
    float swell = 1.0f + part.getSwelling() * 0.15f;
    w *= swell;
    float ca = std::cos(a), sa = std::sin(a);
    float hh = h / 2.0f;
    auto rot = [&](float lx, float ly) -> Vec2 { return rp(pos, ca, sa, lx, ly); };

    // 10-point arm: deltoid cap + bicep bulge + taper to elbow
    float deltW = w * 0.95f;
    float bicepW = w;
    float elbW = w * 0.72f;

    const int N = 10;
    float xo[N] = {-deltW/2, 0, deltW/2, bicepW/2, elbW/2,
                    elbW*0.2f, -elbW*0.2f, -elbW/2, -bicepW/2, -deltW/2};
    float yo[N] = {-hh, -hh*1.02f, -hh, -hh*0.25f, hh,
                    hh, hh, hh, -hh*0.25f, -hh};

    ColorRGBA litSkin = applyLighting(skin, -sa, -ca);
    drawOrganic(pos, a, xo, yo, N, litSkin);

    // Deltoid highlight
    Vec2 dhl = rot(0, -hh * 0.72f);
    ShapeDrawer::filledCircle(static_cast<int>(dhl.x), static_cast<int>(dhl.y),
                               static_cast<int>(w * 0.22f),
                               ColorRGBA(litSkin.r + 3, litSkin.g + 2, litSkin.b + 1, 18));

    // Bicep/tricep separation
    Vec2 sep1 = rot(0, -hh * 0.4f);
    Vec2 sep2 = rot(0, hh * 0.3f);
    ShapeDrawer::line(static_cast<int>(sep1.x), static_cast<int>(sep1.y),
                      static_cast<int>(sep2.x), static_cast<int>(sep2.y),
                      ColorRGBA(Colors::SkinShadow.r, Colors::SkinShadow.g, Colors::SkinShadow.b, 18));

    // Bicep vein
    Vec2 v1 = rot(-w * 0.12f, -hh * 0.3f);
    Vec2 v2 = rot(-w * 0.1f, hh * 0.3f);
    ShapeDrawer::line(static_cast<int>(v1.x), static_cast<int>(v1.y),
                      static_cast<int>(v2.x), static_cast<int>(v2.y),
                      ColorRGBA(130, 155, 185, 14));

    // Outline
    ColorRGBA outline(std::max(0, skin.r - 22), std::max(0, skin.g - 22),
                      std::max(0, skin.b - 22), 40);
    drawOrganicOutline(pos, a, xo, yo, N, outline);

    renderWounds(renderer, part);
}

// ============================================================================
// LOWER ARM
// ============================================================================
void HumanRenderer::renderLowerArm(SDL_Renderer* renderer, const BodyPart& part) {
    ColorRGBA skin = getSkinColor(part);
    Vec2 pos = part.getPosition();
    float a = part.getAngle();
    float w = part.getWidth() * PIXELS_PER_METER * VS_LOWER_ARM;
    float h = part.getHeight() * PIXELS_PER_METER;
    float swell = 1.0f + part.getSwelling() * 0.12f;
    w *= swell;
    float ca = std::cos(a), sa = std::sin(a);
    float hh = h / 2.0f;
    auto rot = [&](float lx, float ly) -> Vec2 { return rp(pos, ca, sa, lx, ly); };

    // Forearm: wider at top (forearm muscles), tapers to wrist
    float topW = w * 0.95f;
    float fmW = w;
    float wristW = w * 0.65f;

    const int N = 8;
    float xo[N] = {-topW/2, topW/2, fmW/2, wristW/2,
                    wristW*0.15f, -wristW*0.15f, -wristW/2, -fmW/2};
    float yo[N] = {-hh, -hh, -hh*0.3f, hh, hh, hh, hh, -hh*0.3f};

    ColorRGBA litSkin = applyLighting(skin, -sa, -ca);
    drawOrganic(pos, a, xo, yo, N, litSkin);

    // Forearm muscle line
    Vec2 fm1 = rot(w * 0.1f, -hh * 0.6f);
    Vec2 fm2 = rot(w * 0.08f, hh * 0.3f);
    ShapeDrawer::line(static_cast<int>(fm1.x), static_cast<int>(fm1.y),
                      static_cast<int>(fm2.x), static_cast<int>(fm2.y),
                      ColorRGBA(Colors::SkinShadow.r, Colors::SkinShadow.g, Colors::SkinShadow.b, 18));

    // Wrist tendons
    for (int i = -1; i <= 1; ++i) {
        Vec2 t1 = rot(i * wristW * 0.18f, hh * 0.5f);
        Vec2 t2 = rot(i * wristW * 0.15f, hh * 0.92f);
        ShapeDrawer::line(static_cast<int>(t1.x), static_cast<int>(t1.y),
                          static_cast<int>(t2.x), static_cast<int>(t2.y),
                          ColorRGBA(Colors::SkinShadow.r, Colors::SkinShadow.g, Colors::SkinShadow.b, 12));
    }

    // Wrist vein
    Vec2 wv1 = rot(-w * 0.1f, hh * 0.1f);
    Vec2 wv2 = rot(-w * 0.08f, hh * 0.7f);
    ShapeDrawer::line(static_cast<int>(wv1.x), static_cast<int>(wv1.y),
                      static_cast<int>(wv2.x), static_cast<int>(wv2.y),
                      ColorRGBA(120, 150, 180, 14));

    // Wrist bone bump
    Vec2 wb = rot(wristW * 0.35f, hh * 0.82f);
    ShapeDrawer::filledCircle(static_cast<int>(wb.x), static_cast<int>(wb.y),
                               std::max(1, static_cast<int>(wristW * 0.12f)),
                               ColorRGBA(skin.r + 4, skin.g + 2, skin.b + 1, 35));

    // Outline
    ColorRGBA outline(std::max(0, skin.r - 22), std::max(0, skin.g - 22),
                      std::max(0, skin.b - 22), 38);
    drawOrganicOutline(pos, a, xo, yo, N, outline);

    renderWounds(renderer, part);
}

// ============================================================================
// HAND
// ============================================================================
void HumanRenderer::renderHand(SDL_Renderer* renderer, const BodyPart& part) {
    ColorRGBA skin = getSkinColor(part);
    Vec2 pos = part.getPosition();
    float a = part.getAngle();
    float w = part.getWidth() * PIXELS_PER_METER * VS_HAND;
    float h = part.getHeight() * PIXELS_PER_METER;
    float ca = std::cos(a), sa = std::sin(a);
    auto rot = [&](float lx, float ly) -> Vec2 { return rp(pos, ca, sa, lx, ly); };

    ColorRGBA litSkin = applyLighting(skin, ca, -sa);
    ColorRGBA palmC = skinTone(litSkin, 0.6f, 0.3f);

    // Palm
    float palmH = h * 0.55f;
    const int pN = 6;
    float px[pN] = {-w*0.4f, w*0.4f, w*0.38f, w*0.25f, -w*0.25f, -w*0.38f};
    float py[pN] = {-palmH*0.45f, -palmH*0.45f, palmH*0.4f, palmH*0.5f, palmH*0.5f, palmH*0.4f};
    drawOrganic(pos, a, px, py, pN, palmC);

    // Palm lines
    Vec2 hl1 = rot(-w * 0.25f, -palmH * 0.1f);
    Vec2 hl2 = rot(w * 0.2f, -palmH * 0.05f);
    ShapeDrawer::line(static_cast<int>(hl1.x), static_cast<int>(hl1.y),
                      static_cast<int>(hl2.x), static_cast<int>(hl2.y),
                      ColorRGBA(Colors::SkinShadow.r, Colors::SkinShadow.g, Colors::SkinShadow.b, 22));

    // Fingers (4)
    ColorRGBA fingerC = skinTone(litSkin, 0.2f, 0.4f);
    float fingerLen = h * 0.5f;
    for (int i = 0; i < 4; ++i) {
        float fx = (-1.5f + i) * w * 0.18f;
        float fLen = fingerLen * (i == 1 ? 1.05f : i == 2 ? 1.0f : i == 0 ? 0.92f : 0.85f);
        float fW = std::max(1.0f, w * 0.14f);

        Vec2 base(fx, palmH * 0.3f);
        Vec2 mid(fx, palmH * 0.3f + fLen * 0.5f);
        Vec2 tip(fx, palmH * 0.3f + fLen);
        base = Vec2(base.x*ca - base.y*sa + pos.x, base.x*sa + base.y*ca + pos.y);
        mid = Vec2(mid.x*ca - mid.y*sa + pos.x, mid.x*sa + mid.y*ca + pos.y);
        tip = Vec2(tip.x*ca - tip.y*sa + pos.x, tip.x*sa + tip.y*ca + pos.y);

        int fw = std::max(1, static_cast<int>(fW));
        ShapeDrawer::thickLine(static_cast<int>(base.x), static_cast<int>(base.y),
                                static_cast<int>(mid.x), static_cast<int>(mid.y), fw, fingerC);
        ShapeDrawer::thickLine(static_cast<int>(mid.x), static_cast<int>(mid.y),
                                static_cast<int>(tip.x), static_cast<int>(tip.y),
                                std::max(1, fw - 1), fingerC);
        // Knuckle
        ShapeDrawer::filledCircle(static_cast<int>(mid.x), static_cast<int>(mid.y),
                                   std::max(1, static_cast<int>(fW * 0.3f)),
                                   ColorRGBA(skin.r - 6, skin.g - 5, skin.b - 3, 35));
        // Nail
        Vec2 nail(fx, palmH * 0.3f + fLen - 0.3f);
        nail = Vec2(nail.x*ca - nail.y*sa + pos.x, nail.x*sa + nail.y*ca + pos.y);
        ShapeDrawer::filledCircle(static_cast<int>(nail.x), static_cast<int>(nail.y),
                                   std::max(1, static_cast<int>(fW * 0.3f)),
                                   ColorRGBA(240, 228, 218, 170));
    }

    // Thumb
    float thumbW = std::max(1.0f, w * 0.17f);
    Vec2 tb(-w * 0.38f, -palmH * 0.1f);
    Vec2 tk(-w * 0.48f, palmH * 0.1f);
    Vec2 tt(-w * 0.5f, palmH * 0.1f + h * 0.2f);
    tb = Vec2(tb.x*ca - tb.y*sa + pos.x, tb.x*sa + tb.y*ca + pos.y);
    tk = Vec2(tk.x*ca - tk.y*sa + pos.x, tk.x*sa + tk.y*ca + pos.y);
    tt = Vec2(tt.x*ca - tt.y*sa + pos.x, tt.x*sa + tt.y*ca + pos.y);
    ShapeDrawer::thickLine(static_cast<int>(tb.x), static_cast<int>(tb.y),
                            static_cast<int>(tk.x), static_cast<int>(tk.y),
                            std::max(1, static_cast<int>(thumbW)), fingerC);
    ShapeDrawer::thickLine(static_cast<int>(tk.x), static_cast<int>(tk.y),
                            static_cast<int>(tt.x), static_cast<int>(tt.y),
                            std::max(1, static_cast<int>(thumbW)), fingerC);

    renderWounds(renderer, part);
}

// ============================================================================
// UPPER LEG
// ============================================================================
void HumanRenderer::renderUpperLeg(SDL_Renderer* renderer, const BodyPart& part) {
    ColorRGBA skin = getSkinColor(part);
    Vec2 pos = part.getPosition();
    float a = part.getAngle();
    float w = part.getWidth() * PIXELS_PER_METER * VS_UPPER_LEG;
    float h = part.getHeight() * PIXELS_PER_METER;
    float swell = 1.0f + part.getSwelling() * 0.15f;
    w *= swell;
    float ca = std::cos(a), sa = std::sin(a);
    float hh = h / 2.0f;
    auto rot = [&](float lx, float ly) -> Vec2 { return rp(pos, ca, sa, lx, ly); };

    // Thigh: wide at top (glute/quad), tapers to knee
    float topW = w;
    float quadW = w * 0.95f;
    float kneeW = w * 0.65f;

    const int N = 10;
    float xo[N] = {-topW/2, 0, topW/2, quadW/2, kneeW/2,
                    kneeW*0.2f, -kneeW*0.2f, -kneeW/2, -quadW/2, -topW/2};
    float yo[N] = {-hh, -hh, -hh, -hh*0.3f, hh,
                    hh, hh, hh, -hh*0.3f, -hh};

    ColorRGBA litSkin = applyLighting(skin, -sa, -ca);
    drawOrganic(pos, a, xo, yo, N, litSkin);

    // Quad center line
    Vec2 ql1 = rot(0, -hh * 0.4f);
    Vec2 ql2 = rot(0, hh * 0.35f);
    ShapeDrawer::line(static_cast<int>(ql1.x), static_cast<int>(ql1.y),
                      static_cast<int>(ql2.x), static_cast<int>(ql2.y),
                      ColorRGBA(Colors::SkinShadow.r, Colors::SkinShadow.g, Colors::SkinShadow.b, 15));

    // Inner thigh shadow
    Vec2 it1 = rot(-w * 0.28f, -hh * 0.3f);
    Vec2 it2 = rot(-w * 0.2f, hh * 0.3f);
    ShapeDrawer::line(static_cast<int>(it1.x), static_cast<int>(it1.y),
                      static_cast<int>(it2.x), static_cast<int>(it2.y),
                      ColorRGBA(Colors::SkinShadow.r, Colors::SkinShadow.g, Colors::SkinShadow.b, 18));

    // Kneecap
    Vec2 knee = rot(0, hh * 0.85f);
    ShapeDrawer::filledCircle(static_cast<int>(knee.x), static_cast<int>(knee.y),
                               static_cast<int>(kneeW * 0.25f),
                               ColorRGBA(skin.r + 2, skin.g + 2, skin.b + 1, 30));

    // Outline
    ColorRGBA outline(std::max(0, skin.r - 22), std::max(0, skin.g - 22),
                      std::max(0, skin.b - 22), 38);
    drawOrganicOutline(pos, a, xo, yo, N, outline);

    renderWounds(renderer, part);
}

// ============================================================================
// LOWER LEG
// ============================================================================
void HumanRenderer::renderLowerLeg(SDL_Renderer* renderer, const BodyPart& part) {
    ColorRGBA skin = getSkinColor(part);
    Vec2 pos = part.getPosition();
    float a = part.getAngle();
    float w = part.getWidth() * PIXELS_PER_METER * VS_LOWER_LEG;
    float h = part.getHeight() * PIXELS_PER_METER;
    float swell = 1.0f + part.getSwelling() * 0.12f;
    w *= swell;
    float ca = std::cos(a), sa = std::sin(a);
    float hh = h / 2.0f;
    auto rot = [&](float lx, float ly) -> Vec2 { return rp(pos, ca, sa, lx, ly); };

    // Calf: calf bulge then taper to ankle
    float topW = w * 0.78f;
    float calfW = w;
    float ankleW = w * 0.55f;

    const int N = 10;
    float xo[N] = {-topW/2, 0, topW/2, calfW/2, calfW/2*0.8f,
                    ankleW/2, ankleW*0.15f, -ankleW*0.15f, -ankleW/2, -calfW/2};
    float yo[N] = {-hh, -hh, -hh, -hh*0.28f, hh*0.15f,
                    hh, hh, hh, hh, -hh*0.28f};

    ColorRGBA litSkin = applyLighting(skin, -sa, -ca);
    drawOrganic(pos, a, xo, yo, N, litSkin);

    // Shin highlight
    Vec2 sh1 = rot(w * 0.04f, -hh * 0.5f);
    Vec2 sh2 = rot(0, hh * 0.6f);
    ShapeDrawer::line(static_cast<int>(sh1.x), static_cast<int>(sh1.y),
                      static_cast<int>(sh2.x), static_cast<int>(sh2.y),
                      ColorRGBA(Colors::SkinHighlight.r, Colors::SkinHighlight.g, Colors::SkinHighlight.b, 22));

    // Calf muscle shadow
    Vec2 cm1 = rot(w * 0.15f, -hh * 0.4f);
    Vec2 cm2 = rot(w * 0.18f, -hh * 0.1f);
    Vec2 cm3 = rot(w * 0.06f, hh * 0.2f);
    ShapeDrawer::line(static_cast<int>(cm1.x), static_cast<int>(cm1.y),
                      static_cast<int>(cm2.x), static_cast<int>(cm2.y),
                      ColorRGBA(Colors::SkinShadow.r, Colors::SkinShadow.g, Colors::SkinShadow.b, 16));
    ShapeDrawer::line(static_cast<int>(cm2.x), static_cast<int>(cm2.y),
                      static_cast<int>(cm3.x), static_cast<int>(cm3.y),
                      ColorRGBA(Colors::SkinShadow.r, Colors::SkinShadow.g, Colors::SkinShadow.b, 12));

    // Achilles
    Vec2 ac1 = rot(0, hh * 0.35f);
    Vec2 ac2 = rot(0, hh * 0.92f);
    ShapeDrawer::line(static_cast<int>(ac1.x), static_cast<int>(ac1.y),
                      static_cast<int>(ac2.x), static_cast<int>(ac2.y),
                      ColorRGBA(Colors::SkinShadow.r, Colors::SkinShadow.g, Colors::SkinShadow.b, 18));

    // Ankle bones
    for (int s = -1; s <= 1; s += 2) {
        Vec2 ab = rot(s * ankleW * 0.5f, hh * 0.85f);
        ShapeDrawer::filledCircle(static_cast<int>(ab.x), static_cast<int>(ab.y),
                                   std::max(1, static_cast<int>(ankleW * 0.15f)),
                                   ColorRGBA(skin.r + 3, skin.g + 2, skin.b + 1, 30));
    }

    // Outline
    ColorRGBA outline(std::max(0, skin.r - 22), std::max(0, skin.g - 22),
                      std::max(0, skin.b - 22), 38);
    drawOrganicOutline(pos, a, xo, yo, N, outline);

    renderWounds(renderer, part);
}

// ============================================================================
// FOOT
// ============================================================================
void HumanRenderer::renderFoot(SDL_Renderer* renderer, const BodyPart& part) {
    ColorRGBA skin = getSkinColor(part);
    Vec2 pos = part.getPosition();
    float a = part.getAngle();
    float w = part.getWidth() * PIXELS_PER_METER * VS_FOOT;
    float h = part.getHeight() * PIXELS_PER_METER;
    float ca = std::cos(a), sa = std::sin(a);
    auto rot = [&](float lx, float ly) -> Vec2 { return rp(pos, ca, sa, lx, ly); };

    ColorRGBA litSkin = applyLighting(skin, 0, -1);

    // Foot shape
    const int N = 8;
    float xo[N] = {-w*0.38f, w*0.38f, w*0.48f, w*0.45f,
                    w*0.3f, -w*0.1f, -w*0.32f, -w*0.42f};
    float yo[N] = {-h*0.45f, -h*0.45f, -h*0.1f, h*0.3f, h*0.42f, h*0.42f, h*0.3f, -h*0.1f};
    drawOrganic(pos, a, xo, yo, N, litSkin);

    // Toes (5)
    for (int i = 0; i < 5; ++i) {
        float tx = w * (0.2f + i * 0.1f);
        float toeR = (i == 0) ? 2.0f : std::max(1.0f, 1.5f - i * 0.1f);
        Vec2 toe = rot(tx, -h * 0.05f + std::abs(i - 1) * 0.25f);
        ShapeDrawer::filledCircle(static_cast<int>(toe.x), static_cast<int>(toe.y),
                                   static_cast<int>(toeR), skinTone(litSkin, 0.2f, 0.4f));
        // Toenail
        Vec2 nail = rot(tx + 0.3f, -h * 0.05f + std::abs(i - 1) * 0.25f - 0.2f);
        ShapeDrawer::filledCircle(static_cast<int>(nail.x), static_cast<int>(nail.y),
                                   std::max(0, static_cast<int>(toeR * 0.5f)),
                                   ColorRGBA(240, 228, 218, 150));
    }

    // Arch shadow
    Vec2 arch1 = rot(-w * 0.1f, h * 0.22f);
    Vec2 arch2 = rot(w * 0.1f, h * 0.28f);
    ShapeDrawer::line(static_cast<int>(arch1.x), static_cast<int>(arch1.y),
                      static_cast<int>(arch2.x), static_cast<int>(arch2.y),
                      ColorRGBA(Colors::SkinShadow.r, Colors::SkinShadow.g, Colors::SkinShadow.b, 25));

    renderWounds(renderer, part);
}

// ============================================================================
// MUSCLE DETAIL (stub - integrated into body part renderers)
// ============================================================================
void HumanRenderer::renderMuscleDetail(SDL_Renderer*, const Vec2&,
                                         float, float, float, bool) {}

// ============================================================================
// WOUNDS
// ============================================================================
void HumanRenderer::renderWounds(SDL_Renderer* renderer, const BodyPart& part) {
    Vec2 pos = part.getPosition();
    float angle = part.getAngle();
    for (const auto& wound : part.getWoundMarks()) {
        WoundRenderer::renderWound(renderer, wound, pos, angle);
    }
    if (part.isFractured()) {
        float w = part.getWidth() * PIXELS_PER_METER;
        Vec2 fp(pos.x, pos.y);
        float ba = angle + 0.5f;
        int bx = static_cast<int>(fp.x), by = static_cast<int>(fp.y);
        ShapeDrawer::thickLine(bx, by,
            bx + static_cast<int>(std::cos(ba) * w * 0.4f),
            by + static_cast<int>(std::sin(ba) * w * 0.4f), 2, Colors::Bone);
        ShapeDrawer::filledCircle(bx, by, static_cast<int>(w * 0.25f),
                                   ColorRGBA(Colors::Blood.r, Colors::Blood.g, Colors::Blood.b, 140));
    }
}

// ============================================================================
// CONNECTORS
// ============================================================================
void HumanRenderer::renderConnectors(SDL_Renderer* renderer, const Ragdoll& ragdoll) {
    auto* head = ragdoll.getBodyPart(BodyPartType::Head);
    auto* neck = ragdoll.getBodyPart(BodyPartType::Neck);
    auto* ut = ragdoll.getBodyPart(BodyPartType::UpperTorso);
    auto* lt = ragdoll.getBodyPart(BodyPartType::LowerTorso);
    auto* ual = ragdoll.getBodyPart(BodyPartType::UpperArmLeft);
    auto* lal = ragdoll.getBodyPart(BodyPartType::LowerArmLeft);
    auto* hl = ragdoll.getBodyPart(BodyPartType::HandLeft);
    auto* ull = ragdoll.getBodyPart(BodyPartType::UpperLegLeft);
    auto* lll = ragdoll.getBodyPart(BodyPartType::LowerLegLeft);
    auto* fl = ragdoll.getBodyPart(BodyPartType::FootLeft);
    auto* uar = ragdoll.getBodyPart(BodyPartType::UpperArmRight);
    auto* lar = ragdoll.getBodyPart(BodyPartType::LowerArmRight);
    auto* hr = ragdoll.getBodyPart(BodyPartType::HandRight);
    auto* ulr = ragdoll.getBodyPart(BodyPartType::UpperLegRight);
    auto* llr = ragdoll.getBodyPart(BodyPartType::LowerLegRight);
    auto* fr = ragdoll.getBodyPart(BodyPartType::FootRight);

    float PPM = PIXELS_PER_METER;

    // Visual widths for connectors (match rendered widths)
    float neckVW = NECK_WIDTH * PPM * VS_NECK;
    float headVW = HEAD_RADIUS * PPM * VS_HEAD * 0.7f;
    float utVW = UPPER_TORSO_WIDTH * PPM * VS_TORSO;
    float ltVW = LOWER_TORSO_WIDTH * PPM * VS_TORSO;
    float uaVW = UPPER_ARM_WIDTH * PPM * VS_UPPER_ARM;
    float laVW = LOWER_ARM_WIDTH * PPM * VS_LOWER_ARM;
    float handVW = HAND_WIDTH * PPM * VS_HAND;
    float ulVW = UPPER_LEG_WIDTH * PPM * VS_UPPER_LEG;
    float llVW = LOWER_LEG_WIDTH * PPM * VS_LOWER_LEG;
    float footVW = FOOT_WIDTH * PPM * VS_FOOT * 0.5f;

    // Spine
    if (head && neck) renderJointConnector(renderer, *neck, *head, neckVW, headVW, true);
    if (neck && ut) renderJointConnector(renderer, *ut, *neck, utVW * 0.4f, neckVW, false);
    if (ut && lt) renderJointConnector(renderer, *ut, *lt, utVW * 0.85f, ltVW * 0.95f, false);

    // Shoulders
    if (ut && ual) renderShoulderConnector(renderer, *ut, *ual, true);
    if (ut && uar) renderShoulderConnector(renderer, *ut, *uar, false);

    // Elbows
    if (ual && lal) renderJointConnector(renderer, *ual, *lal, uaVW * 0.72f, laVW * 0.95f, true);
    if (uar && lar) renderJointConnector(renderer, *uar, *lar, uaVW * 0.72f, laVW * 0.95f, true);

    // Wrists
    if (lal && hl) renderJointConnector(renderer, *lal, *hl, laVW * 0.65f, handVW, false);
    if (lar && hr) renderJointConnector(renderer, *lar, *hr, laVW * 0.65f, handVW, false);

    // Hips
    if (lt && ull) renderJointConnector(renderer, *lt, *ull, ltVW * 0.42f, ulVW, true);
    if (lt && ulr) renderJointConnector(renderer, *lt, *ulr, ltVW * 0.42f, ulVW, true);

    // Knees
    if (ull && lll) renderJointConnector(renderer, *ull, *lll, ulVW * 0.65f, llVW * 0.78f, true);
    if (ulr && llr) renderJointConnector(renderer, *ulr, *llr, ulVW * 0.65f, llVW * 0.78f, true);

    // Ankles
    if (lll && fl) renderJointConnector(renderer, *lll, *fl, llVW * 0.55f, footVW, false);
    if (llr && fr) renderJointConnector(renderer, *llr, *fr, llVW * 0.55f, footVW, false);
}

void HumanRenderer::renderJointConnector(SDL_Renderer* renderer,
                                           const BodyPart& pA, const BodyPart& pB,
                                           float wA, float wB, bool circle) {
    Vec2 posA = pA.getPosition(), posB = pB.getPosition();
    float aA = pA.getAngle(), aB = pB.getAngle();
    float caA = std::cos(aA), saA = std::sin(aA);
    float caB = std::cos(aB), saB = std::sin(aB);

    float hA = pA.getHeight() * PIXELS_PER_METER / 2.0f;
    float hB = pB.getHeight() * PIXELS_PER_METER / 2.0f;
    if (pA.isCircle()) hA = pA.getWidth() * PIXELS_PER_METER / 2.0f;
    if (pB.isCircle()) hB = pB.getWidth() * PIXELS_PER_METER / 2.0f;

    float aeX = posA.x - hA * saA, aeY = posA.y + hA * caA;
    float beX = posB.x + hB * saB, beY = posB.y - hB * caB;
    float midX = (aeX + beX) / 2.0f, midY = (aeY + beY) / 2.0f;
    float avgA = (aA + aB) / 2.0f;

    float avgBruise = (pA.getBruiseLevel() + pB.getBruiseLevel()) / 2.0f;
    ColorRGBA skin = Colors::Skin;
    if (avgBruise > 0.0f) skin = ColorRGBA::lerp(skin, Colors::Bruise, avgBruise * 0.5f);

    float cosAvg = std::cos(avgA), sinAvg = std::sin(avgA);
    ColorRGBA litSkin = applyLighting(skin, -sinAvg * 0.5f, -cosAvg * 0.5f);
    litSkin = applyAmbientOcclusion(litSkin, 0.06f);

    if (circle) {
        int r = static_cast<int>((wA + wB) / 2.0f * 0.5f);
        ShapeDrawer::filledCircle(static_cast<int>(midX), static_cast<int>(midY), r, litSkin);
    }

    float hwA = wA / 2.0f, hwB = wB / 2.0f;
    Sint16 vx[4] = {
        static_cast<Sint16>(aeX + hwA * caA), static_cast<Sint16>(aeX - hwA * caA),
        static_cast<Sint16>(beX - hwB * caB), static_cast<Sint16>(beX + hwB * caB)
    };
    Sint16 vy[4] = {
        static_cast<Sint16>(aeY + hwA * saA), static_cast<Sint16>(aeY - hwA * saA),
        static_cast<Sint16>(beY - hwB * saB), static_cast<Sint16>(beY + hwB * saB)
    };
    ShapeDrawer::filledPolygon(vx, vy, 4, litSkin);
}

void HumanRenderer::renderShoulderConnector(SDL_Renderer* renderer,
                                              const BodyPart& torso, const BodyPart& arm,
                                              bool isLeft) {
    Vec2 tP = torso.getPosition(), aP = arm.getPosition();
    float tA = torso.getAngle(), aA = arm.getAngle();
    float tC = std::cos(tA), tS = std::sin(tA), aC = std::cos(aA), aS = std::sin(aA);

    float tW = torso.getWidth() * PIXELS_PER_METER * VS_TORSO / 2.0f;
    float tH = torso.getHeight() * PIXELS_PER_METER / 2.0f;
    float aW = arm.getWidth() * PIXELS_PER_METER * VS_UPPER_ARM / 2.0f;
    float aH = arm.getHeight() * PIXELS_PER_METER / 2.0f;

    float side = isLeft ? -1.0f : 1.0f;

    float tsX = tP.x + (side * tW) * tC - (-tH * 0.7f) * tS;
    float tsY = tP.y + (side * tW) * tS + (-tH * 0.7f) * tC;
    float ts2X = tP.x + (side * tW * 0.88f) * tC - (-tH * 0.3f) * tS;
    float ts2Y = tP.y + (side * tW * 0.88f) * tS + (-tH * 0.3f) * tC;
    float atX = aP.x + aH * aS, atY = aP.y - aH * aC;

    Sint16 vx[4] = {static_cast<Sint16>(tsX), static_cast<Sint16>(ts2X),
                     static_cast<Sint16>(atX - aW * aC), static_cast<Sint16>(atX + aW * aC)};
    Sint16 vy[4] = {static_cast<Sint16>(tsY), static_cast<Sint16>(ts2Y),
                     static_cast<Sint16>(atY - aW * aS), static_cast<Sint16>(atY + aW * aS)};

    ColorRGBA skin = getSkinColor(torso);
    ColorRGBA litSkin = applyLighting(skin, -tS * 0.5f, -0.5f);
    litSkin = applyAmbientOcclusion(litSkin, 0.04f);
    ShapeDrawer::filledPolygon(vx, vy, 4, litSkin);

    // Deltoid cap
    float dMidX = (tsX + atX) / 2.0f, dMidY = (tsY + atY) / 2.0f;
    ShapeDrawer::filledCircle(static_cast<int>(dMidX), static_cast<int>(dMidY),
                               static_cast<int>(aW * 1.05f), litSkin);
}

} // namespace sim
