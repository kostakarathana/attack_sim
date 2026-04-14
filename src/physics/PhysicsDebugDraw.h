#pragma once

#include <SDL2/SDL.h>
#include <box2d/box2d.h>
#include "core/Constants.h"

namespace sim {

class PhysicsDebugDraw : public b2Draw {
public:
    PhysicsDebugDraw();
    ~PhysicsDebugDraw() override;

    void setRenderer(SDL_Renderer* renderer) { m_renderer = renderer; }

    void DrawPolygon(const b2Vec2* vertices, int32 vertexCount, const b2Color& color) override;
    void DrawSolidPolygon(const b2Vec2* vertices, int32 vertexCount, const b2Color& color) override;
    void DrawCircle(const b2Vec2& center, float radius, const b2Color& color) override;
    void DrawSolidCircle(const b2Vec2& center, float radius, const b2Vec2& axis, const b2Color& color) override;
    void DrawSegment(const b2Vec2& p1, const b2Vec2& p2, const b2Color& color) override;
    void DrawTransform(const b2Transform& xf) override;
    void DrawPoint(const b2Vec2& p, float size, const b2Color& color) override;

private:
    SDL_Renderer* m_renderer = nullptr;

    int toScreenX(float x) const { return static_cast<int>(x * PIXELS_PER_METER); }
    int toScreenY(float y) const { return static_cast<int>(y * PIXELS_PER_METER); }
};

} // namespace sim
