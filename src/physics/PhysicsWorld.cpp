#include "PhysicsWorld.h"
#include "CollisionListener.h"

namespace sim {

PhysicsWorld::PhysicsWorld() = default;
PhysicsWorld::~PhysicsWorld() = default;

void PhysicsWorld::init() {
    b2Vec2 gravity(GRAVITY_X, GRAVITY_Y);
    m_world = std::make_unique<b2World>(gravity);

    m_collisionListener = std::make_unique<CollisionListener>();
    m_world->SetContactListener(m_collisionListener.get());

    // Create ground body for mouse joints
    b2BodyDef groundDef;
    groundDef.position.Set(0.0f, 0.0f);
    m_groundBody = m_world->CreateBody(&groundDef);
}

void PhysicsWorld::step(float dt) {
    if (m_world) {
        m_collisionListener->clearFrameData();
        m_world->Step(dt, VELOCITY_ITERATIONS, POSITION_ITERATIONS);
    }
}

void PhysicsWorld::reset() {
    m_collisionListener.reset();
    m_world.reset();
    m_groundBody = nullptr;
    init();
}

b2Body* PhysicsWorld::createStaticBody(float x, float y) {
    b2BodyDef bodyDef;
    bodyDef.type = b2_staticBody;
    bodyDef.position.Set(x, y);
    return m_world->CreateBody(&bodyDef);
}

b2Body* PhysicsWorld::createDynamicBody(float x, float y, float angle) {
    b2BodyDef bodyDef;
    bodyDef.type = b2_dynamicBody;
    bodyDef.position.Set(x, y);
    bodyDef.angle = angle;
    bodyDef.linearDamping = 0.1f;
    bodyDef.angularDamping = 0.3f;
    return m_world->CreateBody(&bodyDef);
}

void PhysicsWorld::addBoxFixture(b2Body* body, float halfWidth, float halfHeight,
                                  float density, float friction, float restitution,
                                  uint16_t categoryBits, uint16_t maskBits,
                                  void* userData) {
    b2PolygonShape shape;
    shape.SetAsBox(halfWidth, halfHeight);

    b2FixtureDef fixtureDef;
    fixtureDef.shape = &shape;
    fixtureDef.density = density;
    fixtureDef.friction = friction;
    fixtureDef.restitution = restitution;
    fixtureDef.filter.categoryBits = categoryBits;
    fixtureDef.filter.maskBits = maskBits;
    fixtureDef.userData.pointer = reinterpret_cast<uintptr_t>(userData);

    body->CreateFixture(&fixtureDef);
}

void PhysicsWorld::addCircleFixture(b2Body* body, float radius,
                                     float density, float friction, float restitution,
                                     uint16_t categoryBits, uint16_t maskBits,
                                     void* userData) {
    b2CircleShape shape;
    shape.m_radius = radius;

    b2FixtureDef fixtureDef;
    fixtureDef.shape = &shape;
    fixtureDef.density = density;
    fixtureDef.friction = friction;
    fixtureDef.restitution = restitution;
    fixtureDef.filter.categoryBits = categoryBits;
    fixtureDef.filter.maskBits = maskBits;
    fixtureDef.userData.pointer = reinterpret_cast<uintptr_t>(userData);

    body->CreateFixture(&fixtureDef);
}

void PhysicsWorld::addPolygonFixture(b2Body* body, const b2Vec2* vertices, int count,
                                      float density, float friction, float restitution,
                                      void* userData) {
    b2PolygonShape shape;
    shape.Set(vertices, count);

    b2FixtureDef fixtureDef;
    fixtureDef.shape = &shape;
    fixtureDef.density = density;
    fixtureDef.friction = friction;
    fixtureDef.restitution = restitution;
    fixtureDef.userData.pointer = reinterpret_cast<uintptr_t>(userData);

    body->CreateFixture(&fixtureDef);
}

b2RevoluteJoint* PhysicsWorld::createRevoluteJoint(b2Body* bodyA, b2Body* bodyB,
                                                     const b2Vec2& anchor,
                                                     float lowerAngle, float upperAngle,
                                                     bool enableLimit,
                                                     float motorSpeed,
                                                     float maxMotorTorque) {
    b2RevoluteJointDef jointDef;
    jointDef.Initialize(bodyA, bodyB, anchor);
    jointDef.enableLimit = enableLimit;
    jointDef.lowerAngle = lowerAngle;
    jointDef.upperAngle = upperAngle;
    jointDef.enableMotor = maxMotorTorque > 0.0f;
    jointDef.motorSpeed = motorSpeed;
    jointDef.maxMotorTorque = maxMotorTorque;
    jointDef.collideConnected = false;

    return static_cast<b2RevoluteJoint*>(m_world->CreateJoint(&jointDef));
}

b2MouseJoint* PhysicsWorld::createMouseJoint(b2Body* body, const b2Vec2& target,
                                              float maxForce, float frequency,
                                              float dampingRatio) {
    b2MouseJointDef jointDef;
    jointDef.bodyA = m_groundBody;
    jointDef.bodyB = body;
    jointDef.target = target;
    jointDef.maxForce = maxForce;

    // Box2D v2.4.1 uses stiffness/damping instead of frequencyHz/dampingRatio
    float stiffness, damping;
    b2LinearStiffness(stiffness, damping, frequency, dampingRatio,
                      jointDef.bodyA, jointDef.bodyB);
    jointDef.stiffness = stiffness;
    jointDef.damping = damping;

    return static_cast<b2MouseJoint*>(m_world->CreateJoint(&jointDef));
}

void PhysicsWorld::destroyJoint(b2Joint* joint) {
    if (joint && m_world) {
        m_world->DestroyJoint(joint);
    }
}

void PhysicsWorld::destroyBody(b2Body* body) {
    if (body && m_world) {
        m_world->DestroyBody(body);
    }
}

b2Body* PhysicsWorld::queryPoint(const b2Vec2& point) {
    // AABB query around the point
    b2AABB aabb;
    b2Vec2 d(0.001f, 0.001f);
    aabb.lowerBound = point - d;
    aabb.upperBound = point + d;

    class QueryCallback : public b2QueryCallback {
    public:
        b2Vec2 m_point;
        b2Body* m_result = nullptr;

        bool ReportFixture(b2Fixture* fixture) override {
            if (fixture->GetBody()->GetType() == b2_dynamicBody) {
                if (fixture->TestPoint(m_point)) {
                    m_result = fixture->GetBody();
                    return false; // Stop query
                }
            }
            return true; // Continue query
        }
    };

    QueryCallback callback;
    callback.m_point = point;
    m_world->QueryAABB(&callback, aabb);
    return callback.m_result;
}

void PhysicsWorld::setGravity(float x, float y) {
    m_world->SetGravity(b2Vec2(x, y));
}

} // namespace sim
