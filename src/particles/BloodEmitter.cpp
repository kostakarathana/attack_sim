#include "BloodEmitter.h"
#include "math/MathUtils.h"
#include "core/Types.h"
#include "core/Constants.h"

namespace sim {

void BloodEmitter::emitImpact(ParticlePool& pool, const Vec2& position,
                               const Vec2& impactNormal, float force) {
    float intensity = clampf(force / 60.0f, 0.15f, 1.0f);
    int count = static_cast<int>(10 + intensity * 50);

    float baseAngle = std::atan2(impactNormal.y, impactNormal.x);

    for (int i = 0; i < count; ++i) {
        Particle* p = pool.acquire();
        if (!p) break;

        float angle = baseAngle + randomFloat(-1.5f, 1.5f);
        float speed = randomFloat(50.0f, 280.0f) * intensity;

        p->position = position + Vec2(randomFloat(-3, 3), randomFloat(-3, 3));
        p->velocity = Vec2::fromAngle(angle) * speed;
        p->maxLifetime = randomFloat(3.0f, BLOOD_PARTICLE_LIFETIME);
        p->startSize = randomFloat(2.0f, 5.0f) * intensity;
        p->endSize = p->startSize * 0.5f;
        p->size = p->startSize;
        p->damping = BLOOD_DAMPING;
        p->affectedByGravity = true;
        // Color variation: bright arterial to dark venous
        float colorVar = randomFloat(0, 1);
        if (colorVar < 0.3f) {
            p->color = ColorRGBA(200 + static_cast<uint8_t>(randomFloat(0,55)), 10, 10, 255);
        } else if (colorVar < 0.7f) {
            p->color = ColorRGBA::lerp(Colors::BrightBlood, Colors::Blood, randomFloat(0, 1));
        } else {
            p->color = ColorRGBA::lerp(Colors::Blood, Colors::DarkBlood, randomFloat(0, 1));
        }
        p->rotation = randomAngle();
        p->rotationSpeed = randomFloat(-2, 2);
    }
}

void BloodEmitter::emitArterial(ParticlePool& pool, const Vec2& position,
                                  const Vec2& direction, float dt) {
    // Pulsing spray effect
    static float pulseTimer = 0.0f;
    pulseTimer += dt;
    float pulse = 0.5f + 0.5f * std::sin(pulseTimer * 8.0f); // Heartbeat-like pulse

    int count = static_cast<int>(2 + pulse * 5);

    for (int i = 0; i < count; ++i) {
        Particle* p = pool.acquire();
        if (!p) break;

        float baseAngle = std::atan2(direction.y, direction.x);
        float angle = baseAngle + randomFloat(-0.3f, 0.3f);
        float speed = (100.0f + pulse * 150.0f) + randomFloat(-20, 20);

        p->position = position;
        p->velocity = Vec2::fromAngle(angle) * speed;
        p->maxLifetime = randomFloat(1.5f, 4.0f);
        p->startSize = randomFloat(2.0f, 3.5f);
        p->endSize = p->startSize * 0.4f;
        p->size = p->startSize;
        p->damping = 0.97f;
        p->affectedByGravity = true;
        p->color = Colors::BrightBlood;
        p->rotation = randomAngle();
    }
}

void BloodEmitter::emitDrip(ParticlePool& pool, const Vec2& position) {
    Particle* p = pool.acquire();
    if (!p) return;

    p->position = position;
    p->velocity = Vec2(randomFloat(-5, 5), randomFloat(8, 25));
    p->maxLifetime = randomFloat(5.0f, 10.0f);
    p->startSize = randomFloat(3.0f, 5.5f);
    p->endSize = p->startSize * 1.4f;
    p->size = p->startSize;
    p->damping = 0.999f;
    p->affectedByGravity = true;
    p->color = ColorRGBA::lerp(Colors::Blood, Colors::DarkBlood, randomFloat(0, 0.5f));
    p->rotation = 0.0f;
    p->rotationSpeed = 0.0f;
}

void BloodEmitter::emitSplatter(ParticlePool& pool, const Vec2& position,
                                  const Vec2& wallNormal, float velocity) {
    float intensity = clampf(velocity / 15.0f, 0.3f, 1.0f);
    int count = static_cast<int>(8 + intensity * 20);

    // Splatter particles spread along the wall surface
    Vec2 tangent = wallNormal.perpendicular();

    for (int i = 0; i < count; ++i) {
        Particle* p = pool.acquire();
        if (!p) break;

        // Mix of along-wall and away-from-wall movement
        float tangentSpeed = randomFloat(-80, 80) * intensity;
        float normalSpeed = randomFloat(5, 30) * intensity;

        p->position = position + tangent * randomFloat(-5, 5);
        p->velocity = tangent * tangentSpeed + wallNormal * normalSpeed;
        p->maxLifetime = randomFloat(3.0f, 10.0f);
        p->startSize = randomFloat(1.0f, 3.0f);
        p->endSize = p->startSize * 1.5f; // Splatter expands
        p->size = p->startSize;
        p->damping = 0.93f;
        p->affectedByGravity = true;
        p->color = ColorRGBA::lerp(Colors::Blood, Colors::DarkBlood, randomFloat(0, 1));
        p->rotation = randomAngle();
        p->rotationSpeed = randomFloat(-1, 1);
    }
}

void BloodEmitter::emitMist(ParticlePool& pool, const Vec2& position, float intensity) {
    int count = static_cast<int>(15 + intensity * 50);

    for (int i = 0; i < count; ++i) {
        Particle* p = pool.acquire();
        if (!p) break;

        float angle = randomAngle();
        float speed = randomFloat(15, 90) * intensity;

        p->position = position + Vec2(randomFloat(-8, 8), randomFloat(-8, 8));
        p->velocity = Vec2::fromAngle(angle) * speed;
        p->maxLifetime = randomFloat(0.8f, 3.0f);
        p->startSize = randomFloat(1.0f, 3.5f);
        p->endSize = p->startSize * 2.5f;
        p->size = p->startSize;
        p->damping = 0.94f;
        p->affectedByGravity = false;
        p->color = ColorRGBA(180 + static_cast<uint8_t>(randomFloat(0,40)),
                              static_cast<uint8_t>(randomFloat(5,30)),
                              static_cast<uint8_t>(randomFloat(5,20)), 120);
        p->rotation = randomAngle();
        p->rotationSpeed = randomFloat(-5, 5);
    }
}

} // namespace sim
