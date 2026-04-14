#pragma once

#include "Particle.h"
#include "ParticlePool.h"
#include "math/Vec2.h"
#include "core/Types.h"

namespace sim {

struct EmitterConfig {
    Vec2 position;
    Vec2 direction;
    float spread = 1.0f;           // Angle spread in radians
    float minSpeed = 20.0f;
    float maxSpeed = 100.0f;
    float minLifetime = 0.5f;
    float maxLifetime = 3.0f;
    float minSize = 1.0f;
    float maxSize = 4.0f;
    float endSizeMultiplier = 0.5f;
    float gravity = 1.0f;
    float damping = 0.98f;
    ColorRGBA colorStart;
    ColorRGBA colorEnd;
    int burstCount = 10;
    float emitRate = 0.0f;         // Particles per second (0 = burst only)
    bool randomRotation = true;
};

class ParticleEmitter {
public:
    ParticleEmitter();

    void init(const EmitterConfig& config, ParticlePool& pool);
    void emit(int count, ParticlePool& pool);
    void update(float dt, ParticlePool& pool);

    void setPosition(const Vec2& pos) { m_config.position = pos; }
    void setDirection(const Vec2& dir) { m_config.direction = dir; }
    void setActive(bool active) { m_active = active; }
    bool isActive() const { return m_active; }

    const EmitterConfig& getConfig() const { return m_config; }

private:
    void emitParticle(ParticlePool& pool);

    EmitterConfig m_config;
    bool m_active = false;
    float m_emitAccumulator = 0.0f;
};

} // namespace sim
