#include "ParticlePool.h"
#include "core/Constants.h"

namespace sim {

ParticlePool::ParticlePool() = default;

ParticlePool::ParticlePool(int maxSize) {
    init(maxSize);
}

void ParticlePool::init(int maxSize) {
    m_maxSize = maxSize;
    m_particles.resize(maxSize);
    m_activeCount = 0;
    m_nextFree = 0;
}

void ParticlePool::reset() {
    for (auto& p : m_particles) {
        p.alive = false;
    }
    m_activeCount = 0;
    m_nextFree = 0;
}

Particle* ParticlePool::acquire() {
    if (m_activeCount >= m_maxSize) {
        // Find oldest particle to recycle
        float maxLife = -1.0f;
        int oldestIdx = 0;
        for (int i = 0; i < m_maxSize; ++i) {
            if (m_particles[i].alive && m_particles[i].lifetime > maxLife) {
                maxLife = m_particles[i].lifetime;
                oldestIdx = i;
            }
        }
        m_particles[oldestIdx].alive = false;
        m_activeCount--;
        m_nextFree = oldestIdx;
    }

    // Find next free slot
    for (int i = 0; i < m_maxSize; ++i) {
        int idx = (m_nextFree + i) % m_maxSize;
        if (!m_particles[idx].alive) {
            m_particles[idx] = Particle{};
            m_particles[idx].alive = true;
            m_activeCount++;
            m_nextFree = (idx + 1) % m_maxSize;
            return &m_particles[idx];
        }
    }

    return nullptr;
}

void ParticlePool::release(Particle* particle) {
    if (particle && particle->alive) {
        particle->alive = false;
        m_activeCount--;
    }
}

void ParticlePool::releaseAll() {
    for (auto& p : m_particles) {
        p.alive = false;
    }
    m_activeCount = 0;
    m_nextFree = 0;
}

void ParticlePool::update(float dt, float gravityY, float floorY) {
    for (auto& p : m_particles) {
        if (!p.alive) continue;

        p.lifetime += dt;

        if (p.lifetime >= p.maxLifetime) {
            p.alive = false;
            m_activeCount--;
            continue;
        }

        if (p.stoppedOnSurface) continue;

        // Apply gravity
        if (p.affectedByGravity) {
            p.velocity.y += gravityY * BLOOD_GRAVITY_SCALE * dt;
        }

        // Apply acceleration
        p.velocity += p.acceleration * dt;

        // Apply damping
        p.velocity *= p.damping;

        // Update position
        p.position += p.velocity * dt;

        // Rotation
        p.rotation += p.rotationSpeed * dt;

        // Floor collision (in screen coordinates)
        if (p.position.y >= floorY) {
            p.position.y = floorY;
            p.velocity = Vec2(0, 0);
            p.stoppedOnSurface = true;
        }

        // Update size
        p.size = p.getCurrentSize();
    }
}

} // namespace sim
