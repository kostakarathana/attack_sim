#include "ShapeDrawer.h"
#include <SDL2/SDL2_gfxPrimitives.h>
#include <cmath>

namespace sim {

SDL_Renderer* ShapeDrawer::s_renderer = nullptr;

void ShapeDrawer::filledCircle(int x, int y, int radius, const ColorRGBA& color) {
    filledCircleRGBA(s_renderer, x, y, radius, color.r, color.g, color.b, color.a);
    aacircleRGBA(s_renderer, x, y, radius, color.r, color.g, color.b, color.a);
}

void ShapeDrawer::filledEllipse(int x, int y, int rx, int ry, const ColorRGBA& color) {
    filledEllipseRGBA(s_renderer, x, y, rx, ry, color.r, color.g, color.b, color.a);
    aaellipseRGBA(s_renderer, x, y, rx, ry, color.r, color.g, color.b, color.a);
}

void ShapeDrawer::filledRect(int x, int y, int w, int h, const ColorRGBA& color) {
    boxRGBA(s_renderer, x, y, x + w, y + h, color.r, color.g, color.b, color.a);
}

void ShapeDrawer::filledRoundedRect(int x, int y, int w, int h, int radius, const ColorRGBA& color) {
    roundedBoxRGBA(s_renderer, x, y, x + w, y + h, radius,
                   color.r, color.g, color.b, color.a);
}

void ShapeDrawer::filledPolygon(const Sint16* vx, const Sint16* vy, int n, const ColorRGBA& color) {
    filledPolygonRGBA(s_renderer, vx, vy, n, color.r, color.g, color.b, color.a);
    aapolygonRGBA(s_renderer, vx, vy, n, color.r, color.g, color.b, color.a);
}

void ShapeDrawer::filledTriangle(int x1, int y1, int x2, int y2, int x3, int y3, const ColorRGBA& color) {
    filledTrigonRGBA(s_renderer, x1, y1, x2, y2, x3, y3,
                     color.r, color.g, color.b, color.a);
    aatrigonRGBA(s_renderer, x1, y1, x2, y2, x3, y3,
                 color.r, color.g, color.b, color.a);
}

void ShapeDrawer::circle(int x, int y, int radius, const ColorRGBA& color) {
    aacircleRGBA(s_renderer, x, y, radius, color.r, color.g, color.b, color.a);
}

void ShapeDrawer::ellipse(int x, int y, int rx, int ry, const ColorRGBA& color) {
    aaellipseRGBA(s_renderer, x, y, rx, ry, color.r, color.g, color.b, color.a);
}

void ShapeDrawer::line(int x1, int y1, int x2, int y2, const ColorRGBA& color) {
    aalineRGBA(s_renderer, x1, y1, x2, y2, color.r, color.g, color.b, color.a);
}

void ShapeDrawer::thickLine(int x1, int y1, int x2, int y2, int width, const ColorRGBA& color) {
    thickLineRGBA(s_renderer, x1, y1, x2, y2, width, color.r, color.g, color.b, color.a);
}

void ShapeDrawer::polygon(const Sint16* vx, const Sint16* vy, int n, const ColorRGBA& color) {
    aapolygonRGBA(s_renderer, vx, vy, n, color.r, color.g, color.b, color.a);
}

void ShapeDrawer::filledRotatedRect(float cx, float cy, float w, float h,
                                     float angle, const ColorRGBA& color) {
    float hw = w / 2.0f;
    float hh = h / 2.0f;

    float cosA = std::cos(angle);
    float sinA = std::sin(angle);

    // Four corners relative to center
    Vec2 corners[4] = {
        {-hw, -hh},
        { hw, -hh},
        { hw,  hh},
        {-hw,  hh}
    };

    Sint16 vx[4], vy[4];
    for (int i = 0; i < 4; ++i) {
        float rx = corners[i].x * cosA - corners[i].y * sinA;
        float ry = corners[i].x * sinA + corners[i].y * cosA;
        vx[i] = static_cast<Sint16>(cx + rx);
        vy[i] = static_cast<Sint16>(cy + ry);
    }

    filledPolygon(vx, vy, 4, color);
}

void ShapeDrawer::arc(int x, int y, int radius, int start, int end, const ColorRGBA& color) {
    arcRGBA(s_renderer, x, y, radius, start, end, color.r, color.g, color.b, color.a);
}

void ShapeDrawer::bezier(const Sint16* vx, const Sint16* vy, int n, int s, const ColorRGBA& color) {
    bezierRGBA(s_renderer, vx, vy, n, s, color.r, color.g, color.b, color.a);
}

} // namespace sim
