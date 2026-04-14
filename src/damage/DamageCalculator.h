#pragma once

#include "DamageType.h"
#include "ragdoll/BodyPartType.h"

namespace sim {

// Calculates damage type and severity from physics impulse data
class DamageCalculator {
public:
    struct DamageResult {
        DamageType type;
        SeverityLevel severity;
        float damageAmount;
        float bleedRate;
        bool causesBleed;
        bool causesFracture;
    };

    // Calculate damage from impact impulse
    static DamageResult calculateImpactDamage(float impulse, float relativeVelocity,
                                               BodyPartType bodyPart,
                                               bool isWallHit, bool isGroundHit);

    // Calculate damage from sustained force (crushing)
    static DamageResult calculateCrushDamage(float force, float duration,
                                              BodyPartType bodyPart);

    // Calculate damage from joint stress
    static DamageResult calculateJointDamage(float stress, float threshold,
                                              BodyPartType bodyPart);

private:
    static SeverityLevel classifyImpactSeverity(float impulse, BodyPartType bodyPart);
    static DamageType classifyImpactType(float impulse, float velocity,
                                          BodyPartType bodyPart, bool isWallHit);
};

} // namespace sim
