#include "WoundRenderer.h"
#include <SDL2/SDL2_gfxPrimitives.h>
#include "core/Types.h"
#include "core/Constants.h"
#include "math/MathUtils.h"

namespace sim {

void WoundRenderer::renderBruise(SDL_Renderer* renderer, const Vec2& screenPos,
                                  float size, float intensity, float angle) {
    int cx = static_cast<int>(screenPos.x);
    int cy = static_cast<int>(screenPos.y);
    int r = static_cast<int>(size * 3.0f + intensity * 8.0f);

    uint8_t alpha = static_cast<uint8_t>(clampf(intensity * 180.0f, 20.0f, 180.0f));

    // Dark bruise center
    filledEllipseRGBA(renderer, cx, cy,
        static_cast<Sint16>(r), static_cast<Sint16>(r * 0.8f),
        Colors::DeepBruise.r, Colors::DeepBruise.g, Colors::DeepBruise.b, alpha);

    // Lighter bruise halo
    filledEllipseRGBA(renderer, cx, cy,
        static_cast<Sint16>(r * 1.3f), static_cast<Sint16>(r),
        Colors::Bruise.r, Colors::Bruise.g, Colors::Bruise.b,
        static_cast<uint8_t>(alpha * 0.5f));
}

void WoundRenderer::renderCut(SDL_Renderer* renderer, const Vec2& screenPos,
                               float size, float angle) {
    int cx = static_cast<int>(screenPos.x);
    int cy = static_cast<int>(screenPos.y);
    int length = static_cast<int>(size * 8.0f + 5.0f);

    float dx = std::cos(angle) * length / 2;
    float dy = std::sin(angle) * length / 2;

    // Skin separation (lighter inner edge)
    thickLineRGBA(renderer,
        static_cast<Sint16>(cx - dx * 1.1f), static_cast<Sint16>(cy - dy * 1.1f),
        static_cast<Sint16>(cx + dx * 1.1f), static_cast<Sint16>(cy + dy * 1.1f),
        3, Colors::DarkRed.r, Colors::DarkRed.g, Colors::DarkRed.b, 200);

    // Exposed subcutaneous tissue
    thickLineRGBA(renderer,
        static_cast<Sint16>(cx - dx * 0.9f), static_cast<Sint16>(cy - dy * 0.9f),
        static_cast<Sint16>(cx + dx * 0.9f), static_cast<Sint16>(cy + dy * 0.9f),
        2, Colors::Muscle.r, Colors::Muscle.g, Colors::Muscle.b, 180);

    // Bright blood center (active bleeding)
    aalineRGBA(renderer,
        static_cast<Sint16>(cx - dx * 0.8f), static_cast<Sint16>(cy - dy * 0.8f),
        static_cast<Sint16>(cx + dx * 0.8f), static_cast<Sint16>(cy + dy * 0.8f),
        Colors::BrightBlood.r, Colors::BrightBlood.g, Colors::BrightBlood.b, 255);

    // Blood seepage around cut
    for (int i = 0; i < 3; ++i) {
        float t = randomFloat(0.2f, 0.8f);
        float bx = cx - dx + t * dx * 2;
        float by = cy - dy + t * dy * 2;
        float perpX = -dy * 0.15f + randomFloat(-2, 2);
        float perpY = dx * 0.15f + randomFloat(-2, 2);
        filledCircleRGBA(renderer,
            static_cast<Sint16>(bx + perpX), static_cast<Sint16>(by + perpY),
            static_cast<Sint16>(1 + size * 0.5f),
            Colors::Blood.r, Colors::Blood.g, Colors::Blood.b, 180);
    }
}

void WoundRenderer::renderFracture(SDL_Renderer* renderer, const Vec2& screenPos,
                                    float size, float angle, bool compound) {
    int cx = static_cast<int>(screenPos.x);
    int cy = static_cast<int>(screenPos.y);

    if (compound) {
        // Compound fracture - bone protruding through skin with gore
        int woundSize = static_cast<int>(size * 4.0f + 4.0f);
        int boneSize = static_cast<int>(size * 3.0f + 3.0f);

        // Large blood pool around wound
        filledCircleRGBA(renderer, cx, cy,
            static_cast<Sint16>(woundSize + 6),
            Colors::DarkBlood.r, Colors::DarkBlood.g, Colors::DarkBlood.b, 180);

        // Wound opening - exposed tissue layers
        filledCircleRGBA(renderer, cx, cy,
            static_cast<Sint16>(woundSize + 3),
            Colors::Muscle.r, Colors::Muscle.g, Colors::Muscle.b, 220);

        // Fat layer
        filledCircleRGBA(renderer, cx, cy,
            static_cast<Sint16>(woundSize),
            200, 180, 120, 200);

        // Deep wound interior
        filledCircleRGBA(renderer, cx, cy,
            static_cast<Sint16>(woundSize - 2),
            Colors::DarkBlood.r, Colors::DarkBlood.g, Colors::DarkBlood.b, 230);

        // Bone fragment protruding
        float bx = std::cos(angle) * boneSize * 0.6f;
        float by = std::sin(angle) * boneSize * 0.6f;
        thickLineRGBA(renderer,
            static_cast<Sint16>(cx - bx * 0.3f), static_cast<Sint16>(cy - by * 0.3f),
            static_cast<Sint16>(cx + bx), static_cast<Sint16>(cy + by),
            3, Colors::Bone.r, Colors::Bone.g, Colors::Bone.b, 240);

        // Bone tip highlight
        filledCircleRGBA(renderer,
            static_cast<Sint16>(cx + bx), static_cast<Sint16>(cy + by),
            2, 255, 250, 240, 200);

        // Blood dripping from bone
        thickLineRGBA(renderer,
            static_cast<Sint16>(cx + bx * 0.5f), static_cast<Sint16>(cy + by * 0.5f),
            static_cast<Sint16>(cx + bx * 0.5f + randomFloat(-2, 2)),
            static_cast<Sint16>(cy + by * 0.5f + boneSize * 0.8f),
            1, Colors::BrightBlood.r, Colors::BrightBlood.g, Colors::BrightBlood.b, 200);

        // Tissue strands
        for (int i = 0; i < 3; ++i) {
            float a = angle + randomFloat(-0.8f, 0.8f);
            float len = woundSize * randomFloat(0.5f, 1.0f);
            aalineRGBA(renderer, cx, cy,
                static_cast<Sint16>(cx + std::cos(a) * len),
                static_cast<Sint16>(cy + std::sin(a) * len),
                Colors::Muscle.r, Colors::Muscle.g, Colors::Muscle.b, 150);
        }
    } else {
        // Closed fracture - severe swelling and deep bruising
        int swellSize = static_cast<int>(size * 5.0f + 6.0f);

        // Outer swelling halo
        filledEllipseRGBA(renderer, cx, cy,
            static_cast<Sint16>(swellSize * 1.3f), static_cast<Sint16>(swellSize),
            Colors::Bruise.r, Colors::Bruise.g, Colors::Bruise.b,
            static_cast<uint8_t>(100));

        // Inner deep bruise
        filledEllipseRGBA(renderer, cx, cy,
            static_cast<Sint16>(swellSize), static_cast<Sint16>(swellSize * 0.7f),
            Colors::DeepBruise.r, Colors::DeepBruise.g, Colors::DeepBruise.b, 180);

        // Angular deformation showing bone displacement
        float dx = std::cos(angle + 0.3f) * swellSize * 0.7f;
        float dy = std::sin(angle + 0.3f) * swellSize * 0.7f;
        thickLineRGBA(renderer,
            static_cast<Sint16>(cx - dx), static_cast<Sint16>(cy - dy),
            static_cast<Sint16>(cx + dx), static_cast<Sint16>(cy + dy),
            2, Colors::DeepBruise.r, Colors::DeepBruise.g, Colors::DeepBruise.b, 200);

        // Bone bump under skin
        float bumpX = std::cos(angle) * swellSize * 0.3f;
        float bumpY = std::sin(angle) * swellSize * 0.3f;
        filledCircleRGBA(renderer,
            static_cast<Sint16>(cx + bumpX), static_cast<Sint16>(cy + bumpY),
            static_cast<Sint16>(swellSize * 0.25f),
            Colors::Skin.r - 10, Colors::Skin.g - 10, Colors::Skin.b - 5, 150);
    }
}

void WoundRenderer::renderWound(SDL_Renderer* renderer, const BodyPart::WoundMark& wound,
                                  const Vec2& worldPos, float bodyAngle) {
    Vec2 rotatedLocal = wound.localPos.rotated(bodyAngle);
    Vec2 pos(worldPos.x + rotatedLocal.x * PIXELS_PER_METER,
             worldPos.y + rotatedLocal.y * PIXELS_PER_METER);

    switch (wound.type) {
        case DamageType::Bruise:
        case DamageType::DeepBruise:
            renderBruise(renderer, pos, wound.size, 0.7f, wound.rotation);
            break;
        case DamageType::Cut:
        case DamageType::Laceration:
            renderCut(renderer, pos, wound.size, wound.rotation + bodyAngle);
            break;
        case DamageType::Fracture:
            renderFracture(renderer, pos, wound.size, wound.rotation + bodyAngle, false);
            break;
        case DamageType::CompoundFracture:
            renderFracture(renderer, pos, wound.size, wound.rotation + bodyAngle, true);
            break;
        default:
            renderBruise(renderer, pos, wound.size * 0.5f, 0.3f, wound.rotation);
            break;
    }
}

} // namespace sim
