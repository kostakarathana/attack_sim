#include "MouseJointManager.h"
#include "physics/PhysicsWorld.h"

namespace sim {

MouseJointManager::~MouseJointManager() {
    // Joint should be destroyed via destroy() before destructor
    m_mouseJoint = nullptr;
    m_targetBody = nullptr;
}

void MouseJointManager::create(PhysicsWorld& world, b2Body* targetBody,
                                const b2Vec2& targetPoint) {
    if (m_mouseJoint) return;

    m_targetBody = targetBody;

    b2MouseJointDef jd;
    jd.bodyA = world.getGroundBody();
    jd.bodyB = targetBody;
    jd.target = targetPoint;
    jd.maxForce = m_maxForce * targetBody->GetMass();

    float stiffness, damping;
    b2LinearStiffness(stiffness, damping, m_frequencyHz, m_dampingRatio,
                      jd.bodyA, jd.bodyB);
    jd.stiffness = stiffness;
    jd.damping = damping;

    m_mouseJoint = static_cast<b2MouseJoint*>(
        world.getWorld()->CreateJoint(&jd));

    targetBody->SetAwake(true);
}

void MouseJointManager::update(const b2Vec2& mouseWorldPos) {
    if (m_mouseJoint) {
        m_mouseJoint->SetTarget(mouseWorldPos);
    }
}

void MouseJointManager::destroy(PhysicsWorld& world) {
    if (m_mouseJoint) {
        world.getWorld()->DestroyJoint(m_mouseJoint);
        m_mouseJoint = nullptr;
        m_targetBody = nullptr;
    }
}

b2Vec2 MouseJointManager::getTarget() const {
    if (m_mouseJoint) {
        return m_mouseJoint->GetTarget();
    }
    return b2Vec2(0, 0);
}

} // namespace sim
