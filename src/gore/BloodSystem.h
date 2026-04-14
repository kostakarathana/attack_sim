#pragma once

#include "BloodPool.h"
#include "BloodSplatter.h"
#include "particles/ParticleSystem.h"
#include "ragdoll/Ragdoll.h"
#include "core/Event.h"
#include <memory>

namespace sim {

// Manages all blood/gore visual effects
class BloodSystem {
public:
    BloodSystem();
    ~BloodSystem();

    void init(float floorY);
    void reset();
    void update(float dt, const Ragdoll& ragdoll);

    ParticleSystem& getParticleSystem() { return m_particleSystem; }
    const ParticleSystem& getParticleSystem() const { return m_particleSystem; }

    BloodPoolManager& getPoolManager() { return m_poolManager; }
    const BloodPoolManager& getPoolManager() const { return m_poolManager; }

    BloodSplatterManager& getSplatterManager() { return m_splatterManager; }
    const BloodSplatterManager& getSplatterManager() const { return m_splatterManager; }

    float getFloorY() const { return m_floorY; }

private:
    void onDamageEvent(const DamageEvent& event);
    void updateBloodDrips(float dt, const Ragdoll& ragdoll);
    void checkParticlePoolCollisions();

    ParticleSystem m_particleSystem;
    BloodPoolManager m_poolManager;
    BloodSplatterManager m_splatterManager;

    float m_floorY;
    float m_dripTimer = 0.0f;

    uint32_t m_damageEventHandler = 0;
};

} // namespace sim
