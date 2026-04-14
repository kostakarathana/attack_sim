#include "ParticleSystem.h"
#include "core/Constants.h"
#include "core/EventBus.h"
#include "math/MathUtils.h"

namespace sim {

ParticleSystem::ParticleSystem() = default;
ParticleSystem::~ParticleSystem() {
    if (m_bloodEventHandler) {
        EventBus::instance().unsubscribe(m_bloodEventHandler);
    }
}

void ParticleSystem::init(float floorY) {
    m_floorY = floorY;
    m_pool.init(MAX_BLOOD_PARTICLES);
    m_emitters.reserve(32);

    // Subscribe to blood events
    m_bloodEventHandler = EventBus::instance().subscribe<BloodSpawnEvent>(
        [this](const BloodSpawnEvent& event) {
            onBloodSpawn(event);
        }
    );
}

void ParticleSystem::reset() {
    m_pool.reset();
    m_emitters.clear();
}

void ParticleSystem::update(float dt) {
    // Update particle pool
    float gravityPx = GRAVITY_Y * PIXELS_PER_METER;
    m_pool.update(dt, gravityPx, m_floorY);

    // Update active emitters
    for (auto& emitter : m_emitters) {
        if (emitter.isActive()) {
            emitter.update(dt, m_pool);
        }
    }

    // Remove inactive emitters
    m_emitters.erase(
        std::remove_if(m_emitters.begin(), m_emitters.end(),
            [](const ParticleEmitter& e) { return !e.isActive(); }),
        m_emitters.end()
    );
}

void ParticleSystem::spawnBloodBurst(const Vec2& position, const Vec2& direction,
                                      float intensity, int count) {
    if (count < 0) {
        count = static_cast<int>(5 + intensity * 25);
    }

    EmitterConfig config;
    config.position = position;
    config.direction = direction;
    config.spread = 1.5f + intensity * 0.5f;
    config.minSpeed = 30.0f + intensity * 50.0f;
    config.maxSpeed = 80.0f + intensity * 150.0f;
    config.minLifetime = 2.0f;
    config.maxLifetime = BLOOD_PARTICLE_LIFETIME;
    config.minSize = 1.5f + intensity * 1.0f;
    config.maxSize = 3.0f + intensity * 3.0f;
    config.endSizeMultiplier = 0.8f;
    config.gravity = 1.0f;
    config.damping = BLOOD_DAMPING;
    config.colorStart = Colors::BrightBlood;
    config.colorEnd = Colors::DarkBlood;
    config.randomRotation = true;

    ParticleEmitter emitter;
    emitter.init(config, m_pool);
    emitter.emit(count, m_pool);
    // Burst emitters are one-shot, don't need to persist
}

void ParticleSystem::spawnBloodDrip(const Vec2& position, float intensity) {
    EmitterConfig config;
    config.position = position;
    config.direction = Vec2(0.0f, 1.0f); // Drip downward
    config.spread = 0.3f;
    config.minSpeed = 5.0f;
    config.maxSpeed = 20.0f;
    config.minLifetime = 3.0f;
    config.maxLifetime = 6.0f;
    config.minSize = 1.5f;
    config.maxSize = 3.0f;
    config.endSizeMultiplier = 1.2f;
    config.gravity = 1.0f;
    config.damping = 0.995f;
    config.colorStart = Colors::Blood;
    config.colorEnd = Colors::DarkBlood;
    config.emitRate = intensity * 8.0f;

    ParticleEmitter emitter;
    emitter.init(config, m_pool);
    emitter.setActive(true);
    m_emitters.push_back(emitter);
}

void ParticleSystem::onBloodSpawn(const BloodSpawnEvent& event) {
    spawnBloodBurst(event.position, event.direction, event.intensity);
}

} // namespace sim
