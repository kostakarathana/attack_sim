#pragma once

#include <SDL2/SDL.h>
#include "math/Vec2.h"
#include "core/Types.h"

namespace sim {

// Utility class for drawing anti-aliased shapes using SDL2_gfx
class ShapeDrawer {
public:
    static void setRenderer(SDL_Renderer* renderer) { s_renderer = renderer; }

    // Filled shapes
    static void filledCircle(int x, int y, int radius, const ColorRGBA& color);
    static void filledEllipse(int x, int y, int rx, int ry, const ColorRGBA& color);
    static void filledRect(int x, int y, int w, int h, const ColorRGBA& color);
    static void filledRoundedRect(int x, int y, int w, int h, int radius, const ColorRGBA& color);
    static void filledPolygon(const Sint16* vx, const Sint16* vy, int n, const ColorRGBA& color);
    static void filledTriangle(int x1, int y1, int x2, int y2, int x3, int y3, const ColorRGBA& color);

    // Outlined shapes
    static void circle(int x, int y, int radius, const ColorRGBA& color);
    static void ellipse(int x, int y, int rx, int ry, const ColorRGBA& color);
    static void line(int x1, int y1, int x2, int y2, const ColorRGBA& color);
    static void thickLine(int x1, int y1, int x2, int y2, int width, const ColorRGBA& color);
    static void polygon(const Sint16* vx, const Sint16* vy, int n, const ColorRGBA& color);

    // Rotated rectangle (filled)
    static void filledRotatedRect(float cx, float cy, float w, float h,
                                   float angle, const ColorRGBA& color);

    // Arc
    static void arc(int x, int y, int radius, int start, int end, const ColorRGBA& color);

    // Bezier curve
    static void bezier(const Sint16* vx, const Sint16* vy, int n, int s, const ColorRGBA& color);

private:
    static SDL_Renderer* s_renderer;
};

} // namespace sim
