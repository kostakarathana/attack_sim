#include "PhysicsDebugDraw.h"
#include <SDL2/SDL2_gfxPrimitives.h>
#include <vector>

namespace sim {

PhysicsDebugDraw::PhysicsDebugDraw() {
    SetFlags(e_shapeBit | e_jointBit | e_centerOfMassBit);
}

PhysicsDebugDraw::~PhysicsDebugDraw() = default;

void PhysicsDebugDraw::DrawPolygon(const b2Vec2* vertices, int32 vertexCount, const b2Color& color) {
    if (!m_renderer) return;
    for (int i = 0; i < vertexCount; ++i) {
        int j = (i + 1) % vertexCount;
        aalineRGBA(m_renderer,
            toScreenX(vertices[i].x), toScreenY(vertices[i].y),
            toScreenX(vertices[j].x), toScreenY(vertices[j].y),
            static_cast<uint8_t>(color.r * 255),
            static_cast<uint8_t>(color.g * 255),
            static_cast<uint8_t>(color.b * 255),
            180);
    }
}

void PhysicsDebugDraw::DrawSolidPolygon(const b2Vec2* vertices, int32 vertexCount, const b2Color& color) {
    if (!m_renderer) return;
    
    std::vector<Sint16> vx(vertexCount), vy(vertexCount);
    for (int i = 0; i < vertexCount; ++i) {
        vx[i] = toScreenX(vertices[i].x);
        vy[i] = toScreenY(vertices[i].y);
    }
    
    filledPolygonRGBA(m_renderer, vx.data(), vy.data(), vertexCount,
        static_cast<uint8_t>(color.r * 128),
        static_cast<uint8_t>(color.g * 128),
        static_cast<uint8_t>(color.b * 128),
        100);

    aapolygonRGBA(m_renderer, vx.data(), vy.data(), vertexCount,
        static_cast<uint8_t>(color.r * 255),
        static_cast<uint8_t>(color.g * 255),
        static_cast<uint8_t>(color.b * 255),
        200);
}

void PhysicsDebugDraw::DrawCircle(const b2Vec2& center, float radius, const b2Color& color) {
    if (!m_renderer) return;
    aacircleRGBA(m_renderer,
        toScreenX(center.x), toScreenY(center.y),
        static_cast<Sint16>(radius * PIXELS_PER_METER),
        static_cast<uint8_t>(color.r * 255),
        static_cast<uint8_t>(color.g * 255),
        static_cast<uint8_t>(color.b * 255),
        200);
}

void PhysicsDebugDraw::DrawSolidCircle(const b2Vec2& center, float radius, const b2Vec2& axis, const b2Color& color) {
    if (!m_renderer) return;
    int cx = toScreenX(center.x);
    int cy = toScreenY(center.y);
    int r = static_cast<int>(radius * PIXELS_PER_METER);

    filledCircleRGBA(m_renderer, cx, cy, r,
        static_cast<uint8_t>(color.r * 128),
        static_cast<uint8_t>(color.g * 128),
        static_cast<uint8_t>(color.b * 128),
        100);

    aacircleRGBA(m_renderer, cx, cy, r,
        static_cast<uint8_t>(color.r * 255),
        static_cast<uint8_t>(color.g * 255),
        static_cast<uint8_t>(color.b * 255),
        200);

    // Draw axis
    aalineRGBA(m_renderer, cx, cy,
        cx + static_cast<int>(axis.x * radius * PIXELS_PER_METER),
        cy + static_cast<int>(axis.y * radius * PIXELS_PER_METER),
        static_cast<uint8_t>(color.r * 255),
        static_cast<uint8_t>(color.g * 255),
        static_cast<uint8_t>(color.b * 255),
        200);
}

void PhysicsDebugDraw::DrawSegment(const b2Vec2& p1, const b2Vec2& p2, const b2Color& color) {
    if (!m_renderer) return;
    aalineRGBA(m_renderer,
        toScreenX(p1.x), toScreenY(p1.y),
        toScreenX(p2.x), toScreenY(p2.y),
        static_cast<uint8_t>(color.r * 255),
        static_cast<uint8_t>(color.g * 255),
        static_cast<uint8_t>(color.b * 255),
        200);
}

void PhysicsDebugDraw::DrawTransform(const b2Transform& xf) {
    if (!m_renderer) return;
    const float axisScale = 0.4f;
    b2Vec2 p = xf.p;
    b2Vec2 px = p + axisScale * xf.q.GetXAxis();
    b2Vec2 py = p + axisScale * xf.q.GetYAxis();

    aalineRGBA(m_renderer,
        toScreenX(p.x), toScreenY(p.y),
        toScreenX(px.x), toScreenY(px.y),
        255, 0, 0, 200);

    aalineRGBA(m_renderer,
        toScreenX(p.x), toScreenY(p.y),
        toScreenX(py.x), toScreenY(py.y),
        0, 255, 0, 200);
}

void PhysicsDebugDraw::DrawPoint(const b2Vec2& p, float size, const b2Color& color) {
    if (!m_renderer) return;
    filledCircleRGBA(m_renderer,
        toScreenX(p.x), toScreenY(p.y),
        static_cast<Sint16>(size),
        static_cast<uint8_t>(color.r * 255),
        static_cast<uint8_t>(color.g * 255),
        static_cast<uint8_t>(color.b * 255),
        200);
}

} // namespace sim
