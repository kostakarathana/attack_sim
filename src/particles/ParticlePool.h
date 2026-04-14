#pragma once

#include "Particle.h"
#include <vector>

namespace sim {

// Object pool for particle reuse
class ParticlePool {
public:
    ParticlePool();
    explicit ParticlePool(int maxSize);

    void init(int maxSize);
    void reset();

    Particle* acquire();
    void release(Particle* particle);
    void releaseAll();

    void update(float dt, float gravityY, float floorY);

    int getActiveCount() const { return m_activeCount; }
    int getMaxSize() const { return m_maxSize; }

    // Iterate over active particles
    template<typename Func>
    void forEach(Func&& func) {
        for (auto& particle : m_particles) {
            if (particle.alive) {
                func(particle);
            }
        }
    }

    template<typename Func>
    void forEach(Func&& func) const {
        for (const auto& particle : m_particles) {
            if (particle.alive) {
                func(particle);
            }
        }
    }

private:
    std::vector<Particle> m_particles;
    int m_maxSize = 0;
    int m_activeCount = 0;
    int m_nextFree = 0;
};

} // namespace sim
