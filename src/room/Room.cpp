#include "Room.h"
#include "physics/PhysicsWorld.h"
#include "physics/PhysicsConversions.h"

namespace sim {

void Room::create(PhysicsWorld& world) {
    createFloor(world);
    createWalls(world);
    createCeiling(world);
}

void Room::destroy(PhysicsWorld& world) {
    for (auto& surface : m_surfaces) {
        if (surface.getBody()) {
            world.getWorld()->DestroyBody(surface.getBody());
        }
    }
    m_surfaces.clear();
}

void Room::createFloor(PhysicsWorld& world) {
    // Convert floor position from screen to physics
    float centerX = (m_left + m_right) / 2.0f * METERS_PER_PIXEL;
    float centerY = m_bottom * METERS_PER_PIXEL + m_wallThickness / 2.0f;

    float halfWidth = (m_right - m_left) / 2.0f * METERS_PER_PIXEL + m_wallThickness;
    float halfHeight = m_wallThickness / 2.0f;

    b2BodyDef bodyDef;
    bodyDef.type = b2_staticBody;
    bodyDef.position.Set(centerX, centerY);

    b2Body* body = world.getWorld()->CreateBody(&bodyDef);

    b2PolygonShape shape;
    shape.SetAsBox(halfWidth, halfHeight);

    b2FixtureDef fixtureDef;
    fixtureDef.shape = &shape;
    fixtureDef.friction = 0.6f;
    fixtureDef.restitution = 0.2f;
    // Floor collision category
    fixtureDef.filter.categoryBits = 0x0001;
    fixtureDef.filter.maskBits = 0xFFFF;

    body->CreateFixture(&fixtureDef);

    m_surfaces.emplace_back(Surface::Type::Floor, body, 0.6f, 0.2f);
}

void Room::createWalls(PhysicsWorld& world) {
    float roomTop = m_top * METERS_PER_PIXEL;
    float roomBottom = m_bottom * METERS_PER_PIXEL;
    float halfHeight = (roomBottom - roomTop) / 2.0f + m_wallThickness;
    float centerY = (roomTop + roomBottom) / 2.0f;

    // Left wall
    {
        float centerX = m_left * METERS_PER_PIXEL - m_wallThickness / 2.0f;

        b2BodyDef bodyDef;
        bodyDef.type = b2_staticBody;
        bodyDef.position.Set(centerX, centerY);

        b2Body* body = world.getWorld()->CreateBody(&bodyDef);

        b2PolygonShape shape;
        shape.SetAsBox(m_wallThickness / 2.0f, halfHeight);

        b2FixtureDef fixtureDef;
        fixtureDef.shape = &shape;
        fixtureDef.friction = 0.4f;
        fixtureDef.restitution = 0.3f;
        fixtureDef.filter.categoryBits = 0x0001;
        fixtureDef.filter.maskBits = 0xFFFF;

        body->CreateFixture(&fixtureDef);
        m_surfaces.emplace_back(Surface::Type::LeftWall, body, 0.4f, 0.3f);
    }

    // Right wall
    {
        float centerX = m_right * METERS_PER_PIXEL + m_wallThickness / 2.0f;

        b2BodyDef bodyDef;
        bodyDef.type = b2_staticBody;
        bodyDef.position.Set(centerX, centerY);

        b2Body* body = world.getWorld()->CreateBody(&bodyDef);

        b2PolygonShape shape;
        shape.SetAsBox(m_wallThickness / 2.0f, halfHeight);

        b2FixtureDef fixtureDef;
        fixtureDef.shape = &shape;
        fixtureDef.friction = 0.4f;
        fixtureDef.restitution = 0.3f;
        fixtureDef.filter.categoryBits = 0x0001;
        fixtureDef.filter.maskBits = 0xFFFF;

        body->CreateFixture(&fixtureDef);
        m_surfaces.emplace_back(Surface::Type::RightWall, body, 0.4f, 0.3f);
    }
}

void Room::createCeiling(PhysicsWorld& world) {
    float centerX = (m_left + m_right) / 2.0f * METERS_PER_PIXEL;
    float centerY = m_top * METERS_PER_PIXEL - m_wallThickness / 2.0f;

    float halfWidth = (m_right - m_left) / 2.0f * METERS_PER_PIXEL + m_wallThickness;
    float halfHeight = m_wallThickness / 2.0f;

    b2BodyDef bodyDef;
    bodyDef.type = b2_staticBody;
    bodyDef.position.Set(centerX, centerY);

    b2Body* body = world.getWorld()->CreateBody(&bodyDef);

    b2PolygonShape shape;
    shape.SetAsBox(halfWidth, halfHeight);

    b2FixtureDef fixtureDef;
    fixtureDef.shape = &shape;
    fixtureDef.friction = 0.3f;
    fixtureDef.restitution = 0.4f;
    fixtureDef.filter.categoryBits = 0x0001;
    fixtureDef.filter.maskBits = 0xFFFF;

    body->CreateFixture(&fixtureDef);

    m_surfaces.emplace_back(Surface::Type::Ceiling, body, 0.3f, 0.4f);
}

} // namespace sim
