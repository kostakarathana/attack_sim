#pragma once

#include "math/Vec2.h"
#include "core/Types.h"
#include <vector>

namespace sim {

struct BloodSplatterMark {
    Vec2 position;
    Vec2 normal;       // Surface normal
    float size;
    float angle;
    ColorRGBA color;
    float alpha;
    float age;

    // Splatter shape data (stretched ellipse + droplets)
    float stretchX;
    float stretchY;
    int dropletCount;
    struct Droplet {
        float offsetX, offsetY;
        float size;
    };
    std::vector<Droplet> droplets;
};

class BloodSplatterManager {
public:
    BloodSplatterManager();

    void init(int maxSplatters);
    void reset();
    void update(float dt);

    void addWallSplatter(const Vec2& position, const Vec2& wallNormal,
                         float velocity, float size);
    void addFloorSplatter(const Vec2& position, float velocity, float size);

    const std::vector<BloodSplatterMark>& getSplatters() const { return m_splatters; }

private:
    std::vector<BloodSplatterMark> m_splatters;
    int m_maxSplatters;
};

} // namespace sim
