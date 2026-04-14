#include "Camera.h"

namespace sim {

Camera::Camera()
    : m_position(0, 0)
    , m_zoom(1.0f)
    , m_screenWidth(1280)
    , m_screenHeight(720)
{
}

void Camera::init(int screenWidth, int screenHeight) {
    m_screenWidth = screenWidth;
    m_screenHeight = screenHeight;
    m_position = Vec2(0, 0);
    m_zoom = 1.0f;
}

Vec2 Camera::worldToScreen(const Vec2& worldPos) const {
    return Vec2(
        (worldPos.x - m_position.x) * m_zoom + m_screenWidth / 2.0f,
        (worldPos.y - m_position.y) * m_zoom + m_screenHeight / 2.0f
    );
}

Vec2 Camera::screenToWorld(const Vec2& screenPos) const {
    return Vec2(
        (screenPos.x - m_screenWidth / 2.0f) / m_zoom + m_position.x,
        (screenPos.y - m_screenHeight / 2.0f) / m_zoom + m_position.y
    );
}

float Camera::worldToScreenScale(float worldSize) const {
    return worldSize * m_zoom;
}

} // namespace sim
