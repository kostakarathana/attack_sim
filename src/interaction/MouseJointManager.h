#pragma once
#include "math/Vec2.h"
#include <box2d/box2d.h>
#include <SDL2/SDL.h>

namespace sim {

class PhysicsWorld;
class Ragdoll;

class MouseJointManager {
public:
    MouseJointManager() = default;
    ~MouseJointManager();

    void create(PhysicsWorld& world, b2Body* targetBody, const b2Vec2& targetPoint);
    void update(const b2Vec2& mouseWorldPos);
    void destroy(PhysicsWorld& world);

    bool hasJoint() const { return m_mouseJoint != nullptr; }
    b2Body* getTargetBody() const { return m_targetBody; }
    b2Vec2 getTarget() const;

private:
    b2MouseJoint* m_mouseJoint = nullptr;
    b2Body* m_targetBody = nullptr;

    float m_maxForce = 1000.0f;
    float m_frequencyHz = 5.0f;
    float m_dampingRatio = 0.7f;
};

} // namespace sim
