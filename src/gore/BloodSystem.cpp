#include "BloodSystem.h"
#include "core/EventBus.h"
#include "core/Constants.h"
#include "particles/BloodEmitter.h"
#include "math/MathUtils.h"

namespace sim {

BloodSystem::BloodSystem() = default;

BloodSystem::~BloodSystem() {
    if (m_damageEventHandler) {
        EventBus::instance().unsubscribe(m_damageEventHandler);
    }
}

void BloodSystem::init(float floorY) {
    m_floorY = floorY;
    m_particleSystem.init(floorY);
    m_poolManager.init(MAX_BLOOD_POOLS);
    m_splatterManager.init(200);

    m_damageEventHandler = EventBus::instance().subscribe<DamageEvent>(
        [this](const DamageEvent& event) {
            onDamageEvent(event);
        }
    );
}

void BloodSystem::reset() {
    m_particleSystem.reset();
    m_poolManager.reset();
    m_splatterManager.reset();
    m_dripTimer = 0.0f;
}

void BloodSystem::update(float dt, const Ragdoll& ragdoll) {
    m_particleSystem.update(dt);
    m_poolManager.update(dt);
    m_splatterManager.update(dt);

    // Blood drips from bleeding body parts
    updateBloodDrips(dt, ragdoll);

    // Blood particles that reach the floor create pools
    checkParticlePoolCollisions();
}

void BloodSystem::onDamageEvent(const DamageEvent& event) {
    // Create blood effects based on damage type - more intense
    float intensity = clampf(event.amount / 40.0f, 0.15f, 1.0f);

    switch (event.damageType) {
        case DamageType::Cut:
        case DamageType::Laceration:
            m_particleSystem.spawnBloodBurst(event.position, event.direction,
                                             intensity * 0.8f);
            m_particleSystem.spawnBloodBurst(event.position, event.direction * 0.5f,
                                             intensity * 0.3f, 8);
            break;

        case DamageType::CompoundFracture:
            // Massive blood spray
            m_particleSystem.spawnBloodBurst(event.position, event.direction,
                                             intensity * 1.2f);
            m_particleSystem.spawnBloodBurst(event.position, event.direction * -0.3f,
                                             intensity * 0.5f, 15);
            // Wall splatter
            m_splatterManager.addWallSplatter(
                event.position + event.direction * 20.0f,
                event.direction * -1.0f,
                intensity * 15.0f,
                8.0f + intensity * 15.0f);
            // Blood mist
            BloodEmitter::emitMist(m_particleSystem.getPool(),
                                    event.position, intensity * 0.6f);
            break;

        case DamageType::Fracture:
            m_particleSystem.spawnBloodBurst(event.position, event.direction,
                                             intensity * 0.6f);
            break;

        case DamageType::Crush:
            BloodEmitter::emitMist(m_particleSystem.getPool(),
                                    event.position, intensity);
            m_particleSystem.spawnBloodBurst(event.position, Vec2(0, -1),
                                             intensity * 0.4f, 10);
            break;

        default:
            // Minor blood for bruises
            if (intensity > 0.4f) {
                m_particleSystem.spawnBloodBurst(event.position, event.direction,
                                                 intensity * 0.4f, 8);
            }
            break;
    }
}

void BloodSystem::updateBloodDrips(float dt, const Ragdoll& ragdoll) {
    m_dripTimer += dt;
    if (m_dripTimer < 0.1f) return; // Drip check interval
    m_dripTimer = 0.0f;

    for (const auto& part : ragdoll.getBodyParts()) {
        if (!part) continue;

        for (const auto& bleedPoint : part->getBleedPoints()) {
            if (bleedPoint.intensity < 0.05f) continue;

            // Convert local bleed point to world space
            if (!part->getBody()) continue;

            b2Vec2 worldPoint = part->getBody()->GetWorldPoint(
                b2Vec2(bleedPoint.localPos.x, bleedPoint.localPos.y));

            Vec2 worldPos(worldPoint.x * PIXELS_PER_METER,
                         worldPoint.y * PIXELS_PER_METER);

            // Emit drip with probability based on intensity
            if (randomChance(bleedPoint.intensity * 0.3f)) {
                BloodEmitter::emitDrip(m_particleSystem.getPool(), worldPos);
            }
        }
    }
}

void BloodSystem::checkParticlePoolCollisions() {
    m_particleSystem.getPool().forEach([this](Particle& p) {
        if (p.stoppedOnSurface && p.position.y >= m_floorY - 2.0f) {
            // Create or grow blood pool at this position
            m_poolManager.growExisting(p.position, p.size * 0.5f);
        }
    });
}

} // namespace sim
