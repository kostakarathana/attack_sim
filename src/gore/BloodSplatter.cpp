#include "BloodSplatter.h"
#include "math/MathUtils.h"

namespace sim {

BloodSplatterManager::BloodSplatterManager() : m_maxSplatters(200) {}

void BloodSplatterManager::init(int maxSplatters) {
    m_maxSplatters = maxSplatters;
    m_splatters.reserve(maxSplatters);
}

void BloodSplatterManager::reset() {
    m_splatters.clear();
}

void BloodSplatterManager::update(float dt) {
    for (auto& splatter : m_splatters) {
        splatter.age += dt;
        // Slow fade
        if (splatter.age > 60.0f) {
            splatter.alpha = std::max(0.1f, splatter.alpha - 0.005f * dt);
        }
    }
}

void BloodSplatterManager::addWallSplatter(const Vec2& position, const Vec2& wallNormal,
                                             float velocity, float size) {
    if (static_cast<int>(m_splatters.size()) >= m_maxSplatters) {
        m_splatters.erase(m_splatters.begin());
    }

    BloodSplatterMark splatter;
    splatter.position = position;
    splatter.normal = wallNormal;
    splatter.size = size * clampf(velocity / 10.0f, 0.5f, 3.0f);
    splatter.angle = std::atan2(wallNormal.y, wallNormal.x);
    splatter.color = ColorRGBA::lerp(Colors::Blood, Colors::DarkBlood, randomFloat(0.0f, 0.6f));
    splatter.alpha = 0.8f;
    splatter.age = 0.0f;

    // Stretch based on velocity
    splatter.stretchX = 1.0f + velocity * 0.05f;
    splatter.stretchY = 1.0f;

    // Generate droplets around main splatter
    splatter.dropletCount = randomInt(3, 8);
    for (int i = 0; i < splatter.dropletCount; ++i) {
        BloodSplatterMark::Droplet droplet;
        float angle = randomFloat(-PI, PI);
        float dist = randomFloat(splatter.size * 0.5f, splatter.size * 2.0f);
        droplet.offsetX = std::cos(angle) * dist;
        droplet.offsetY = std::sin(angle) * dist;
        droplet.size = randomFloat(1.0f, splatter.size * 0.4f);
        splatter.droplets.push_back(droplet);
    }

    m_splatters.push_back(std::move(splatter));
}

void BloodSplatterManager::addFloorSplatter(const Vec2& position, float velocity, float size) {
    addWallSplatter(position, Vec2(0, -1), velocity, size);
}

} // namespace sim
