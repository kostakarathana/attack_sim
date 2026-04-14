#pragma once

#include "ParticlePool.h"
#include "ParticleEmitter.h"
#include "core/Event.h"
#include <vector>

namespace sim {

class ParticleSystem {
public:
    ParticleSystem();
    ~ParticleSystem();

    void init(float floorY);
    void reset();
    void update(float dt);

    // Spawn blood burst at a point
    void spawnBloodBurst(const Vec2& position, const Vec2& direction,
                         float intensity, int count = -1);

    // Spawn continuous blood drip
    void spawnBloodDrip(const Vec2& position, float intensity);

    // Access pool for rendering
    const ParticlePool& getPool() const { return m_pool; }
    ParticlePool& getPool() { return m_pool; }

    // Active emitters
    const std::vector<ParticleEmitter>& getEmitters() const { return m_emitters; }

    int getActiveParticleCount() const { return m_pool.getActiveCount(); }

private:
    void onBloodSpawn(const BloodSpawnEvent& event);

    ParticlePool m_pool;
    std::vector<ParticleEmitter> m_emitters;
    float m_floorY = 600.0f;

    uint32_t m_bloodEventHandler = 0;
};

} // namespace sim
