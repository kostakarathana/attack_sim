#include "BloodPool.h"
#include "core/Constants.h"
#include "math/MathUtils.h"

namespace sim {

BloodPoolManager::BloodPoolManager() : m_maxPools(MAX_BLOOD_POOLS) {}

void BloodPoolManager::init(int maxPools) {
    m_maxPools = maxPools;
    m_pools.reserve(maxPools);
}

void BloodPoolManager::reset() {
    m_pools.clear();
}

void BloodPoolManager::update(float dt) {
    for (auto& pool : m_pools) {
        pool.age += dt;

        if (pool.growing && pool.radius < pool.maxRadius) {
            pool.radius += pool.growthRate * dt;
            if (pool.radius >= pool.maxRadius) {
                pool.radius = pool.maxRadius;
                pool.growing = false;
            }
        }

        // Slowly fade old pools
        if (pool.age > 30.0f) {
            pool.alpha = std::max(0.2f, pool.alpha - 0.01f * dt);
        }
    }
}

void BloodPoolManager::addPool(const Vec2& position, float maxRadius) {
    // Check if near existing pool
    for (auto& pool : m_pools) {
        if (pool.position.distanceTo(position) < pool.radius + 10.0f) {
            // Grow existing pool instead
            pool.maxRadius = std::min(pool.maxRadius + maxRadius * 0.3f, 60.0f);
            pool.growing = true;
            pool.growthRate = BLOOD_POOL_GROWTH_RATE * PIXELS_PER_METER;
            return;
        }
    }

    if (static_cast<int>(m_pools.size()) >= m_maxPools) {
        // Remove oldest pool
        float maxAge = -1;
        int oldest = 0;
        for (int i = 0; i < static_cast<int>(m_pools.size()); ++i) {
            if (m_pools[i].age > maxAge) {
                maxAge = m_pools[i].age;
                oldest = i;
            }
        }
        m_pools.erase(m_pools.begin() + oldest);
    }

    BloodPool pool;
    pool.position = position;
    pool.radius = 2.0f;
    pool.maxRadius = maxRadius;
    pool.growthRate = BLOOD_POOL_GROWTH_RATE * PIXELS_PER_METER;
    pool.color = ColorRGBA::lerp(Colors::Blood, Colors::DarkBlood, randomFloat(0.2f, 0.8f));
    pool.alpha = 0.7f;
    m_pools.push_back(pool);
}

void BloodPoolManager::growExisting(const Vec2& position, float amount) {
    for (auto& pool : m_pools) {
        if (pool.position.distanceTo(position) < pool.radius + 15.0f) {
            pool.maxRadius = std::min(pool.maxRadius + amount, 60.0f);
            pool.growing = true;
            return;
        }
    }
    addPool(position, amount + 5.0f);
}

} // namespace sim
