#include "ParticleEmitter.h"
#include "math/MathUtils.h"

namespace sim {

ParticleEmitter::ParticleEmitter() = default;

void ParticleEmitter::init(const EmitterConfig& config, ParticlePool& pool) {
    m_config = config;
}

void ParticleEmitter::emit(int count, ParticlePool& pool) {
    for (int i = 0; i < count; ++i) {
        emitParticle(pool);
    }
}

void ParticleEmitter::update(float dt, ParticlePool& pool) {
    if (!m_active || m_config.emitRate <= 0.0f) return;

    m_emitAccumulator += dt * m_config.emitRate;
    while (m_emitAccumulator >= 1.0f) {
        emitParticle(pool);
        m_emitAccumulator -= 1.0f;
    }
}

void ParticleEmitter::emitParticle(ParticlePool& pool) {
    Particle* p = pool.acquire();
    if (!p) return;

    p->position = m_config.position;

    // Random direction within spread
    float baseAngle = std::atan2(m_config.direction.y, m_config.direction.x);
    float angle = baseAngle + randomFloat(-m_config.spread / 2.0f, m_config.spread / 2.0f);
    float speed = randomFloat(m_config.minSpeed, m_config.maxSpeed);

    p->velocity = Vec2::fromAngle(angle) * speed;
    p->acceleration = Vec2(0, 0);

    p->maxLifetime = randomFloat(m_config.minLifetime, m_config.maxLifetime);
    p->lifetime = 0.0f;

    p->startSize = randomFloat(m_config.minSize, m_config.maxSize);
    p->endSize = p->startSize * m_config.endSizeMultiplier;
    p->size = p->startSize;

    p->damping = m_config.damping;
    p->affectedByGravity = m_config.gravity > 0.0f;

    // Interpolate color with some variation
    float colorT = randomFloat(0.0f, 1.0f);
    p->color = ColorRGBA::lerp(m_config.colorStart, m_config.colorEnd, colorT);

    if (m_config.randomRotation) {
        p->rotation = randomAngle();
        p->rotationSpeed = randomFloat(-3.0f, 3.0f);
    }

    p->stoppedOnSurface = false;
}

} // namespace sim
