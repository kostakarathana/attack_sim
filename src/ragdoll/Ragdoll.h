#pragma once

#include "BodyPart.h"
#include "JointDef.h"
#include "ragdoll/BodyPartType.h"
#include "physics/PhysicsWorld.h"
#include <array>
#include <unordered_map>
#include <vector>
#include <memory>

namespace sim {

struct RagdollJoint {
    b2RevoluteJoint* joint = nullptr;
    BodyPartType partA;
    BodyPartType partB;
    bool broken = false;
    bool breakable = true;
    float breakForce = 150.0f;
    float currentStress = 0.0f;
};

class Ragdoll {
public:
    Ragdoll();
    ~Ragdoll();

    Ragdoll(const Ragdoll&) = delete;
    Ragdoll& operator=(const Ragdoll&) = delete;

    void init(PhysicsWorld& physics, float centerX, float centerY);
    void destroy(PhysicsWorld& physics);
    void update(float dt);

    // Body part access
    BodyPart* getBodyPart(BodyPartType type);
    const BodyPart* getBodyPart(BodyPartType type) const;
    const std::array<std::unique_ptr<BodyPart>, BODY_PART_COUNT>& getBodyParts() const { return m_bodyParts; }

    // Joint access
    const std::vector<RagdollJoint>& getJoints() const { return m_joints; }
    RagdollJoint* getJoint(BodyPartType partA, BodyPartType partB);
    void breakJoint(BodyPartType partA, BodyPartType partB, PhysicsWorld& physics);

    // Find which body part a Box2D body belongs to
    BodyPart* findBodyPart(b2Body* body);

    // Apply force/impulse to a specific part
    void applyImpulse(BodyPartType type, const Vec2& impulse, const Vec2& point);
    void applyForce(BodyPartType type, const Vec2& force);

    // State
    bool isAlive() const { return m_alive; }
    void setAlive(bool alive) { m_alive = alive; }

    float getTotalBloodLoss() const { return m_totalBloodLoss; }
    void addBloodLoss(float amount) { m_totalBloodLoss += amount; }

    // Reset position
    void resetPosition(PhysicsWorld& physics, float x, float y);

private:
    std::array<std::unique_ptr<BodyPart>, BODY_PART_COUNT> m_bodyParts;
    std::vector<RagdollJoint> m_joints;

    bool m_alive = true;
    float m_totalBloodLoss = 0.0f;
};

} // namespace sim
