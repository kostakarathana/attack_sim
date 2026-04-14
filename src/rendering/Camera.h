#pragma once

#include <SDL2/SDL.h>
#include "core/Types.h"
#include "math/Vec2.h"

namespace sim {

class Camera {
public:
    Camera();

    void init(int screenWidth, int screenHeight);

    void setPosition(const Vec2& pos) { m_position = pos; }
    void setZoom(float zoom) { m_zoom = zoom; }

    Vec2 getPosition() const { return m_position; }
    float getZoom() const { return m_zoom; }

    // Convert world coordinates to screen coordinates
    Vec2 worldToScreen(const Vec2& worldPos) const;
    // Convert screen coordinates to world coordinates
    Vec2 screenToWorld(const Vec2& screenPos) const;

    float worldToScreenScale(float worldSize) const;

    int getScreenWidth() const { return m_screenWidth; }
    int getScreenHeight() const { return m_screenHeight; }

private:
    Vec2 m_position;
    float m_zoom;
    int m_screenWidth;
    int m_screenHeight;
};

} // namespace sim
