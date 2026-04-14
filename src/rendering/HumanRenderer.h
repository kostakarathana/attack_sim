#pragma once

#include <SDL2/SDL.h>
#include "ragdoll/Ragdoll.h"
#include "damage/DamageSystem.h"
#include "ai/BehaviorSystem.h"

namespace sim {

// Renders the ragdoll human body with anatomical detail, lighting, and expressions
class HumanRenderer {
public:
    void render(SDL_Renderer* renderer, const Ragdoll& ragdoll,
                const DamageSystem& damageSystem,
                const BehaviorSystem::FacialExpression& expression = {},
                EmotionalState emotionalState = EmotionalState::Calm);

private:
    // Body part renderers
    void renderHead(SDL_Renderer* renderer, const BodyPart& head,
                    const DamageSystem& damageSystem,
                    const BehaviorSystem::FacialExpression& expression,
                    EmotionalState emotionalState);
    void renderNeck(SDL_Renderer* renderer, const BodyPart& neck);
    void renderTorso(SDL_Renderer* renderer, const BodyPart& part, bool isUpper);
    void renderUpperArm(SDL_Renderer* renderer, const BodyPart& part);
    void renderLowerArm(SDL_Renderer* renderer, const BodyPart& part);
    void renderHand(SDL_Renderer* renderer, const BodyPart& part);
    void renderUpperLeg(SDL_Renderer* renderer, const BodyPart& part);
    void renderLowerLeg(SDL_Renderer* renderer, const BodyPart& part);
    void renderFoot(SDL_Renderer* renderer, const BodyPart& part);

    // Smooth connectors between adjacent body parts
    void renderConnectors(SDL_Renderer* renderer, const Ragdoll& ragdoll);
    void renderJointConnector(SDL_Renderer* renderer,
                               const BodyPart& partA, const BodyPart& partB,
                               float widthA, float widthB, bool isCircleJoint);
    void renderShoulderConnector(SDL_Renderer* renderer,
                                  const BodyPart& torso, const BodyPart& arm,
                                  bool isLeft);

    // Generic body part with damage overlay and lighting
    void renderBodyPartBase(SDL_Renderer* renderer, const BodyPart& part,
                             const ColorRGBA& baseColor);

    // Face details with expression
    void renderFace(SDL_Renderer* renderer, const Vec2& headCenter,
                    float headRadius, float angle, float damageLevel,
                    const BehaviorSystem::FacialExpression& expression,
                    EmotionalState emotionalState);

    // Skin color calculation based on damage + lighting
    ColorRGBA getSkinColor(const BodyPart& part) const;
    ColorRGBA applyLighting(const ColorRGBA& base, float normalX, float normalY) const;
    ColorRGBA applyAmbientOcclusion(const ColorRGBA& base, float aoFactor) const;

    // Muscle definition lines
    void renderMuscleDetail(SDL_Renderer* renderer, const Vec2& center,
                             float width, float height, float angle, bool isTorso);

    // Wound overlay
    void renderWounds(SDL_Renderer* renderer, const BodyPart& part);

    // Shadow under body
    void renderShadow(SDL_Renderer* renderer, const BodyPart& part);

    // Sweat/tear effects
    void renderSweatDrops(SDL_Renderer* renderer, const Vec2& pos, float intensity);

    // Light direction (normalized, from top-left)
    float m_lightDirX = -0.5f;
    float m_lightDirY = -0.7f;
    float m_ambientLight = 0.45f;
    float m_diffuseStrength = 0.55f;
    float m_specularStrength = 0.15f;
};

} // namespace sim
