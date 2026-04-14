#pragma once

#include "math/Vec2.h"
#include "core/Types.h"

namespace sim {

struct Particle {
    Vec2 position;
    Vec2 velocity;
    Vec2 acceleration;
    ColorRGBA color;
    float lifetime;
    float maxLifetime;
    float size;
    float startSize;
    float endSize;
    float rotation;
    float rotationSpeed;
    float damping;
    bool alive = false;
    bool affectedByGravity = true;
    bool stoppedOnSurface = false;  // Stuck to floor/wall

    float getLifePercent() const {
        return maxLifetime > 0.0f ? lifetime / maxLifetime : 0.0f;
    }

    float getAlpha() const {
        float life = getLifePercent();
        if (life > 0.8f) {
            return 1.0f - (life - 0.8f) / 0.2f;
        }
        return 1.0f;
    }

    float getCurrentSize() const {
        float t = getLifePercent();
        return startSize + (endSize - startSize) * t;
    }
};

} // namespace sim
