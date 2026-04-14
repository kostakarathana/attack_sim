#pragma once

#include <cmath>
#include "MathUtils.h"

namespace sim {

struct Vec2 {
    float x, y;

    Vec2() : x(0.0f), y(0.0f) {}
    Vec2(float x, float y) : x(x), y(y) {}

    Vec2 operator+(const Vec2& o) const { return {x + o.x, y + o.y}; }
    Vec2 operator-(const Vec2& o) const { return {x - o.x, y - o.y}; }
    Vec2 operator*(float s) const { return {x * s, y * s}; }
    Vec2 operator/(float s) const { return {x / s, y / s}; }
    Vec2& operator+=(const Vec2& o) { x += o.x; y += o.y; return *this; }
    Vec2& operator-=(const Vec2& o) { x -= o.x; y -= o.y; return *this; }
    Vec2& operator*=(float s) { x *= s; y *= s; return *this; }

    float length() const { return std::sqrt(x * x + y * y); }
    float lengthSquared() const { return x * x + y * y; }

    float dot(const Vec2& o) const { return x * o.x + y * o.y; }
    float cross(const Vec2& o) const { return x * o.y - y * o.x; }

    Vec2 normalized() const {
        float len = length();
        if (len < 0.0001f) return {0.0f, 0.0f};
        return {x / len, y / len};
    }

    Vec2 perpendicular() const { return {-y, x}; }

    Vec2 rotated(float angle) const {
        float c = std::cos(angle);
        float s = std::sin(angle);
        return {x * c - y * s, x * s + y * c};
    }

    float distanceTo(const Vec2& o) const {
        return (*this - o).length();
    }

    static Vec2 lerp(const Vec2& a, const Vec2& b, float t) {
        return a + (b - a) * clampf(t, 0.0f, 1.0f);
    }

    static Vec2 fromAngle(float angle) {
        return {std::cos(angle), std::sin(angle)};
    }
};

inline Vec2 operator*(float s, const Vec2& v) { return {v.x * s, v.y * s}; }

} // namespace sim
