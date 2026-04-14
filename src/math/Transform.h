#pragma once

#include "math/Vec2.h"

namespace sim {

struct Transform2D {
    Vec2 position;
    float rotation; // radians

    Transform2D() : position(), rotation(0.0f) {}
    Transform2D(Vec2 pos, float rot) : position(pos), rotation(rot) {}
    Transform2D(float x, float y, float rot) : position(x, y), rotation(rot) {}

    Vec2 transformPoint(const Vec2& local) const {
        return position + local.rotated(rotation);
    }

    Vec2 inverseTransformPoint(const Vec2& world) const {
        Vec2 local = world - position;
        return local.rotated(-rotation);
    }

    Vec2 transformDirection(const Vec2& dir) const {
        return dir.rotated(rotation);
    }

    Vec2 up() const { return Vec2(0.0f, -1.0f).rotated(rotation); }
    Vec2 right() const { return Vec2(1.0f, 0.0f).rotated(rotation); }
    Vec2 down() const { return Vec2(0.0f, 1.0f).rotated(rotation); }
};

} // namespace sim
