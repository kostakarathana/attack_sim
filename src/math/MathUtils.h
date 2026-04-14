#pragma once

#include <cmath>
#include <algorithm>
#include <random>

namespace sim {

inline float clampf(float value, float min, float max) {
    return std::max(min, std::min(max, value));
}

inline float lerpf(float a, float b, float t) {
    return a + (b - a) * clampf(t, 0.0f, 1.0f);
}

inline float smoothstep(float edge0, float edge1, float x) {
    float t = clampf((x - edge0) / (edge1 - edge0), 0.0f, 1.0f);
    return t * t * (3.0f - 2.0f * t);
}

inline float remapf(float value, float fromMin, float fromMax, float toMin, float toMax) {
    float t = (value - fromMin) / (fromMax - fromMin);
    return lerpf(toMin, toMax, t);
}

inline float distance(float x1, float y1, float x2, float y2) {
    float dx = x2 - x1;
    float dy = y2 - y1;
    return std::sqrt(dx * dx + dy * dy);
}

inline float lengthSquared(float x, float y) {
    return x * x + y * y;
}

inline float length(float x, float y) {
    return std::sqrt(x * x + y * y);
}

inline void normalize(float& x, float& y) {
    float len = length(x, y);
    if (len > 0.0001f) {
        x /= len;
        y /= len;
    }
}

inline float dot(float x1, float y1, float x2, float y2) {
    return x1 * x2 + y1 * y2;
}

inline float cross2D(float x1, float y1, float x2, float y2) {
    return x1 * y2 - y1 * x2;
}

inline float angleBetween(float x1, float y1, float x2, float y2) {
    float d = dot(x1, y1, x2, y2);
    float l1 = length(x1, y1);
    float l2 = length(x2, y2);
    if (l1 < 0.0001f || l2 < 0.0001f) return 0.0f;
    return std::acos(clampf(d / (l1 * l2), -1.0f, 1.0f));
}

constexpr float PI = 3.14159265358979323846f;
constexpr float TAU = 2.0f * PI;
constexpr float DEG_TO_RAD = PI / 180.0f;
constexpr float RAD_TO_DEG = 180.0f / PI;

inline float toRadians(float degrees) { return degrees * DEG_TO_RAD; }
inline float toDegrees(float radians) { return radians * RAD_TO_DEG; }

// Thread-local random engine
inline std::mt19937& getRandomEngine() {
    thread_local std::mt19937 engine(std::random_device{}());
    return engine;
}

inline float randomFloat(float min, float max) {
    std::uniform_real_distribution<float> dist(min, max);
    return dist(getRandomEngine());
}

inline int randomInt(int min, int max) {
    std::uniform_int_distribution<int> dist(min, max);
    return dist(getRandomEngine());
}

inline float randomAngle() {
    return randomFloat(0.0f, TAU);
}

inline void randomDirection(float& x, float& y) {
    float angle = randomAngle();
    x = std::cos(angle);
    y = std::sin(angle);
}

inline float randomGaussian(float mean, float stddev) {
    std::normal_distribution<float> dist(mean, stddev);
    return dist(getRandomEngine());
}

inline bool randomChance(float probability) {
    return randomFloat(0.0f, 1.0f) < probability;
}

// Easing functions
inline float easeInQuad(float t) { return t * t; }
inline float easeOutQuad(float t) { return t * (2.0f - t); }
inline float easeInOutQuad(float t) {
    return t < 0.5f ? 2.0f * t * t : -1.0f + (4.0f - 2.0f * t) * t;
}
inline float easeOutElastic(float t) {
    if (t <= 0.0f || t >= 1.0f) return t;
    return std::pow(2.0f, -10.0f * t) * std::sin((t - 0.075f) * TAU / 0.3f) + 1.0f;
}

} // namespace sim
