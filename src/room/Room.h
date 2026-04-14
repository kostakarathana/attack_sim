#pragma once
#include "Surface.h"
#include "core/Constants.h"
#include <box2d/box2d.h>
#include <vector>

namespace sim {

class PhysicsWorld;

class Room {
public:
    Room() = default;

    void create(PhysicsWorld& world);
    void destroy(PhysicsWorld& world);

    float getLeft() const { return m_left; }
    float getRight() const { return m_right; }
    float getTop() const { return m_top; }
    float getBottom() const { return m_bottom; }
    float getWidth() const { return m_right - m_left; }
    float getHeight() const { return m_bottom - m_top; }
    float getWallThickness() const { return m_wallThickness; }

    float getFloorY() const { return m_bottom; }
    Vec2 getCenter() const {
        return Vec2((m_left + m_right) / 2.0f, (m_top + m_bottom) / 2.0f);
    }

    const std::vector<Surface>& getSurfaces() const { return m_surfaces; }

private:
    void createFloor(PhysicsWorld& world);
    void createWalls(PhysicsWorld& world);
    void createCeiling(PhysicsWorld& world);

    // Room dimensions in screen pixels
    float m_left = (WINDOW_WIDTH - ROOM_WIDTH_METERS * PIXELS_PER_METER) / 2.0f;
    float m_right = m_left + ROOM_WIDTH_METERS * PIXELS_PER_METER;
    float m_top = (WINDOW_HEIGHT - ROOM_HEIGHT_METERS * PIXELS_PER_METER) / 2.0f;
    float m_bottom = m_top + ROOM_HEIGHT_METERS * PIXELS_PER_METER;
    float m_wallThickness = WALL_THICKNESS; // meters

    std::vector<Surface> m_surfaces;
};

} // namespace sim
