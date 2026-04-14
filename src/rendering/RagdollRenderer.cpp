#include "RagdollRenderer.h"
#include "ShapeDrawer.h"
#include "core/Constants.h"
#include <SDL2/SDL2_gfxPrimitives.h>

namespace sim {

void RagdollRenderer::render(SDL_Renderer* renderer, const Ragdoll& ragdoll,
                              const DamageSystem& damageSystem,
                              const BehaviorSystem::FacialExpression& expression,
                              EmotionalState emotionalState) {
    // Render the human body
    m_humanRenderer.render(renderer, ragdoll, damageSystem, expression, emotionalState);

    if (m_debugDraw) {
        renderDebug(renderer, ragdoll);
    }
}

void RagdollRenderer::renderJoints(SDL_Renderer* renderer, const Ragdoll& ragdoll) {
    for (const auto& joint : ragdoll.getJoints()) {
        if (joint.broken) continue;
        if (!joint.joint) continue;

        b2Vec2 anchorA = joint.joint->GetAnchorA();
        b2Vec2 anchorB = joint.joint->GetAnchorB();

        int ax = static_cast<int>(anchorA.x * PIXELS_PER_METER);
        int ay = static_cast<int>(anchorA.y * PIXELS_PER_METER);
        int bx = static_cast<int>(anchorB.x * PIXELS_PER_METER);
        int by = static_cast<int>(anchorB.y * PIXELS_PER_METER);

        // Joint stress visualization
        float stressRatio = joint.currentStress / joint.breakForce;
        ColorRGBA jointColor;
        if (stressRatio < 0.3f) {
            jointColor = Colors::Green;
        } else if (stressRatio < 0.7f) {
            jointColor = Colors::HealthYellow;
        } else {
            jointColor = Colors::HealthRed;
        }
        jointColor.a = 150;

        aalineRGBA(renderer, ax, ay, bx, by,
                   jointColor.r, jointColor.g, jointColor.b, jointColor.a);
        filledCircleRGBA(renderer, ax, ay, 3,
                         jointColor.r, jointColor.g, jointColor.b, jointColor.a);
    }
}

void RagdollRenderer::renderDebug(SDL_Renderer* renderer, const Ragdoll& ragdoll) {
    // Draw body part outlines
    for (const auto& part : ragdoll.getBodyParts()) {
        if (!part || !part->getBody()) continue;

        Vec2 pos = part->getPosition();
        float angle = part->getAngle();

        ColorRGBA debugColor(0, 255, 0, 80);

        if (part->isCircle()) {
            int r = static_cast<int>(part->getWidth() * PIXELS_PER_METER / 2);
            aacircleRGBA(renderer,
                static_cast<int>(pos.x), static_cast<int>(pos.y),
                r, debugColor.r, debugColor.g, debugColor.b, debugColor.a);
        } else {
            float w = part->getWidth() * PIXELS_PER_METER;
            float h = part->getHeight() * PIXELS_PER_METER;
            float hw = w / 2, hh = h / 2;
            float cosA = std::cos(angle), sinA = std::sin(angle);

            Sint16 vx[4], vy[4];
            Vec2 corners[4] = {{-hw, -hh}, {hw, -hh}, {hw, hh}, {-hw, hh}};
            for (int i = 0; i < 4; ++i) {
                vx[i] = static_cast<Sint16>(pos.x + corners[i].x * cosA - corners[i].y * sinA);
                vy[i] = static_cast<Sint16>(pos.y + corners[i].x * sinA + corners[i].y * cosA);
            }
            aapolygonRGBA(renderer, vx, vy, 4,
                          debugColor.r, debugColor.g, debugColor.b, debugColor.a);
        }

        // Center of mass
        filledCircleRGBA(renderer,
            static_cast<int>(pos.x), static_cast<int>(pos.y),
            2, 255, 255, 0, 200);
    }

    // Draw joints
    renderJoints(renderer, ragdoll);
}

} // namespace sim
