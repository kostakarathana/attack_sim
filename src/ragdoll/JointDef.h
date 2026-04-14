#pragma once

#include "ragdoll/BodyPartType.h"
#include "math/Vec2.h"

namespace sim {

// Definition for creating joints between body parts
struct JointDef {
    BodyPartType partA;
    BodyPartType partB;
    Vec2 anchorA;      // Local anchor on body A (relative to center, in meters)
    Vec2 anchorB;      // Local anchor on body B (relative to center, in meters)
    float lowerAngle;  // Radians
    float upperAngle;  // Radians
    float motorTorque;
    bool enableLimit;
    bool breakable;    // Can this joint break under extreme force?
    float breakForce;  // Force threshold for breaking (N)
};

} // namespace sim
