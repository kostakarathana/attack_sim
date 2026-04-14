#pragma once

#include <SDL2/SDL.h>
#include "ragdoll/Ragdoll.h"
#include "damage/DamageSystem.h"
#include "HumanRenderer.h"
#include "ai/BehaviorSystem.h"

namespace sim {

class RagdollRenderer {
public:
    void render(SDL_Renderer* renderer, const Ragdoll& ragdoll,
                const DamageSystem& damageSystem,
                const BehaviorSystem::FacialExpression& expression = {},
                EmotionalState emotionalState = EmotionalState::Calm);

    void setDebugDraw(bool enable) { m_debugDraw = enable; }
    bool getDebugDraw() const { return m_debugDraw; }

private:
    void renderJoints(SDL_Renderer* renderer, const Ragdoll& ragdoll);
    void renderDebug(SDL_Renderer* renderer, const Ragdoll& ragdoll);

    HumanRenderer m_humanRenderer;
    bool m_debugDraw = false;
};

} // namespace sim
