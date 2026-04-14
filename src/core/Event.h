#pragma once

#include "ragdoll/BodyPartType.h"
#include "damage/DamageType.h"
#include "math/Vec2.h"

namespace sim {

// Events for cross-system communication

struct CollisionEvent {
    BodyPartType bodyPart;
    Vec2 contactPoint;
    Vec2 contactNormal;
    float impulse;          // Total impact impulse (N*s)
    float relativeVelocity; // Impact speed
    bool isWallCollision;
    bool isGroundCollision;
};

struct DamageEvent {
    BodyPartType bodyPart;
    DamageType damageType;
    SeverityLevel severity;
    float amount;
    Vec2 position;
    Vec2 direction;
};

struct JointBreakEvent {
    BodyPartType partA;
    BodyPartType partB;
    float breakForce;
    Vec2 position;
};

struct BloodSpawnEvent {
    Vec2 position;
    Vec2 direction;
    float intensity; // 0-1, controls particle count and spread
    BodyPartType source;
};

struct RagdollGrabbedEvent {
    BodyPartType bodyPart;
    Vec2 grabPoint;
};

struct RagdollReleasedEvent {
    BodyPartType bodyPart;
    Vec2 releaseVelocity;
};

} // namespace sim
