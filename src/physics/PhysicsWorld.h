#pragma once

#include <box2d/box2d.h>
#include "core/Constants.h"
#include "math/Vec2.h"
#include <memory>
#include <vector>

namespace sim {

class CollisionListener;

class PhysicsWorld {
public:
    PhysicsWorld();
    ~PhysicsWorld();

    PhysicsWorld(const PhysicsWorld&) = delete;
    PhysicsWorld& operator=(const PhysicsWorld&) = delete;

    void init();
    void step(float dt);
    void reset();

    b2World* getWorld() { return m_world.get(); }
    const b2World* getWorld() const { return m_world.get(); }

    CollisionListener* getCollisionListener() { return m_collisionListener.get(); }

    // Body creation helpers
    b2Body* createStaticBody(float x, float y);
    b2Body* createDynamicBody(float x, float y, float angle = 0.0f);

    // Shape creation helpers
    void addBoxFixture(b2Body* body, float halfWidth, float halfHeight,
                       float density, float friction, float restitution,
                       uint16_t categoryBits = 0x0001, uint16_t maskBits = 0xFFFF,
                       void* userData = nullptr);

    void addCircleFixture(b2Body* body, float radius,
                          float density, float friction, float restitution,
                          uint16_t categoryBits = 0x0001, uint16_t maskBits = 0xFFFF,
                          void* userData = nullptr);

    void addPolygonFixture(b2Body* body, const b2Vec2* vertices, int count,
                           float density, float friction, float restitution,
                           void* userData = nullptr);

    // Joint creation
    b2RevoluteJoint* createRevoluteJoint(b2Body* bodyA, b2Body* bodyB,
                                          const b2Vec2& anchor,
                                          float lowerAngle, float upperAngle,
                                          bool enableLimit = true,
                                          float motorSpeed = 0.0f,
                                          float maxMotorTorque = 0.0f);

    b2MouseJoint* createMouseJoint(b2Body* body, const b2Vec2& target,
                                    float maxForce, float frequency,
                                    float dampingRatio);

    void destroyJoint(b2Joint* joint);
    void destroyBody(b2Body* body);

    // Query
    b2Body* queryPoint(const b2Vec2& point);

    void setGravity(float x, float y);

private:
    std::unique_ptr<b2World> m_world;
    std::unique_ptr<CollisionListener> m_collisionListener;

    // Ground body for mouse joints
    b2Body* m_groundBody = nullptr;

public:
    b2Body* getGroundBody() { return m_groundBody; }
};

} // namespace sim
