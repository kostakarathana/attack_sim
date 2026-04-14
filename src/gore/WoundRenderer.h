#pragma once

#include <SDL2/SDL.h>
#include "ragdoll/BodyPart.h"
#include "damage/DamageType.h"

namespace sim {

// Renders wound marks, bruises, and damage visuals on body parts
class WoundRenderer {
public:
    static void renderBruise(SDL_Renderer* renderer, const Vec2& screenPos,
                             float size, float intensity, float angle);

    static void renderCut(SDL_Renderer* renderer, const Vec2& screenPos,
                          float size, float angle);

    static void renderFracture(SDL_Renderer* renderer, const Vec2& screenPos,
                               float size, float angle, bool compound);

    static void renderWound(SDL_Renderer* renderer, const BodyPart::WoundMark& wound,
                            const Vec2& worldPos, float bodyAngle);
};

} // namespace sim
