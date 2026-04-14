#pragma once

#include "core/Constants.h"
#include "math/Vec2.h"
#include <box2d/box2d.h>

namespace sim {

// Conversion utilities between pixel and physics coordinates
// Box2D uses meters with Y-up; our screen uses pixels with Y-down

inline b2Vec2 toPhysics(const Vec2& screenPos) {
    return b2Vec2(
        screenPos.x * METERS_PER_PIXEL,
        screenPos.y * METERS_PER_PIXEL
    );
}

inline Vec2 toScreen(const b2Vec2& physPos) {
    return Vec2(
        physPos.x * PIXELS_PER_METER,
        physPos.y * PIXELS_PER_METER
    );
}

inline float toPhysicsLength(float pixels) {
    return pixels * METERS_PER_PIXEL;
}

inline float toScreenLength(float meters) {
    return meters * PIXELS_PER_METER;
}

inline b2Vec2 toPhysicsSize(float widthPx, float heightPx) {
    return b2Vec2(widthPx * METERS_PER_PIXEL, heightPx * METERS_PER_PIXEL);
}

} // namespace sim
