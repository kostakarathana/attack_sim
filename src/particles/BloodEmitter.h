#pragma once

#include "particles/ParticleEmitter.h"
#include "particles/ParticlePool.h"
#include "math/Vec2.h"

namespace sim {

// Specialized blood emitter with presets
class BloodEmitter {
public:
    // Impact blood - sprays out from impact point
    static void emitImpact(ParticlePool& pool, const Vec2& position,
                           const Vec2& impactNormal, float force);

    // Arterial spray - pulsing directed spray
    static void emitArterial(ParticlePool& pool, const Vec2& position,
                              const Vec2& direction, float dt);

    // Drip - slow drops falling
    static void emitDrip(ParticlePool& pool, const Vec2& position);

    // Splatter - high-velocity wall splat
    static void emitSplatter(ParticlePool& pool, const Vec2& position,
                              const Vec2& wallNormal, float velocity);

    // Mist - fine spray from crushing
    static void emitMist(ParticlePool& pool, const Vec2& position, float intensity);
};

} // namespace sim
