#include "Ragdoll.h"
#include "physics/PhysicsConversions.h"
#include <algorithm>

namespace sim {

Ragdoll::Ragdoll() {
    for (auto& part : m_bodyParts) {
        part = std::make_unique<BodyPart>();
    }
}

Ragdoll::~Ragdoll() = default;

BodyPart* Ragdoll::getBodyPart(BodyPartType type) {
    int idx = static_cast<int>(type);
    if (idx >= 0 && idx < BODY_PART_COUNT) {
        return m_bodyParts[idx].get();
    }
    return nullptr;
}

const BodyPart* Ragdoll::getBodyPart(BodyPartType type) const {
    int idx = static_cast<int>(type);
    if (idx >= 0 && idx < BODY_PART_COUNT) {
        return m_bodyParts[idx].get();
    }
    return nullptr;
}

RagdollJoint* Ragdoll::getJoint(BodyPartType partA, BodyPartType partB) {
    for (auto& joint : m_joints) {
        if ((joint.partA == partA && joint.partB == partB) ||
            (joint.partA == partB && joint.partB == partA)) {
            return &joint;
        }
    }
    return nullptr;
}

void Ragdoll::breakJoint(BodyPartType partA, BodyPartType partB, PhysicsWorld& physics) {
    auto* joint = getJoint(partA, partB);
    if (joint && !joint->broken && joint->joint) {
        physics.destroyJoint(joint->joint);
        joint->joint = nullptr;
        joint->broken = true;
    }
}

BodyPart* Ragdoll::findBodyPart(b2Body* body) {
    for (auto& part : m_bodyParts) {
        if (part && part->getBody() == body) {
            return part.get();
        }
    }
    return nullptr;
}

void Ragdoll::applyImpulse(BodyPartType type, const Vec2& impulse, const Vec2& point) {
    auto* part = getBodyPart(type);
    if (part && part->getBody()) {
        part->getBody()->ApplyLinearImpulse(
            b2Vec2(impulse.x, impulse.y),
            b2Vec2(point.x * METERS_PER_PIXEL, point.y * METERS_PER_PIXEL),
            true
        );
    }
}

void Ragdoll::applyForce(BodyPartType type, const Vec2& force) {
    auto* part = getBodyPart(type);
    if (part && part->getBody()) {
        part->getBody()->ApplyForceToCenter(b2Vec2(force.x, force.y), true);
    }
}

void Ragdoll::update(float dt) {
    // Update bleed points on all body parts
    for (auto& part : m_bodyParts) {
        if (part) {
            part->updateBleedPoints(dt);
        }
    }

    // Check joint stress for breakable joints
    for (auto& joint : m_joints) {
        if (!joint.broken && joint.joint && joint.breakable) {
            b2Vec2 reactionForce = joint.joint->GetReactionForce(1.0f / PHYSICS_TIMESTEP);
            joint.currentStress = reactionForce.Length();
        }
    }
}

void Ragdoll::init(PhysicsWorld& physics, float centerX, float centerY) {
    // Initialization done by RagdollFactory
}

void Ragdoll::destroy(PhysicsWorld& physics) {
    // Destroy joints first
    for (auto& joint : m_joints) {
        if (joint.joint && !joint.broken) {
            physics.destroyJoint(joint.joint);
            joint.joint = nullptr;
        }
    }
    m_joints.clear();

    // Destroy bodies
    for (auto& part : m_bodyParts) {
        if (part && part->getBody()) {
            physics.destroyBody(part->getBody());
        }
    }
}

void Ragdoll::resetPosition(PhysicsWorld& physics, float x, float y) {
    destroy(physics);
    m_totalBloodLoss = 0.0f;
    m_alive = true;

    for (auto& part : m_bodyParts) {
        part = std::make_unique<BodyPart>();
    }
    m_joints.clear();
}

} // namespace sim
