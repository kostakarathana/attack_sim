#pragma once

#include "math/Vec2.h"
#include "core/Types.h"
#include <vector>

namespace sim {

struct BloodPool {
    Vec2 position;
    float radius;
    float maxRadius;
    float growthRate;
    ColorRGBA color;
    float alpha;
    float age;
    bool growing;

    BloodPool()
        : radius(0.0f), maxRadius(20.0f), growthRate(1.0f)
        , color(Colors::DarkBlood), alpha(0.8f), age(0.0f), growing(true) {}
};

class BloodPoolManager {
public:
    BloodPoolManager();

    void init(int maxPools);
    void reset();
    void update(float dt);

    void addPool(const Vec2& position, float maxRadius);
    void growExisting(const Vec2& position, float amount);

    const std::vector<BloodPool>& getPools() const { return m_pools; }

private:
    std::vector<BloodPool> m_pools;
    int m_maxPools;
};

} // namespace sim
