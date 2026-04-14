#include "DamageCalculator.h"
#include "core/Constants.h"
#include "math/MathUtils.h"

namespace sim {

DamageCalculator::DamageResult DamageCalculator::calculateImpactDamage(
    float impulse, float relativeVelocity,
    BodyPartType bodyPart, bool isWallHit, bool isGroundHit) {

    DamageResult result;
    result.type = classifyImpactType(impulse, relativeVelocity, bodyPart, isWallHit);
    result.severity = classifyImpactSeverity(impulse, bodyPart);

    float multiplier = bodyPartDamageMultiplier(bodyPart);

    // Base damage from impulse
    result.damageAmount = impulse * 0.005f * multiplier;

    // Velocity bonus for high-speed impacts
    if (relativeVelocity > 40.0f) {
        result.damageAmount *= 1.0f + (relativeVelocity - 40.0f) * 0.003f;
    }

    // Wall/ground impacts are harder surfaces
    if (isWallHit || isGroundHit) {
        result.damageAmount *= 1.02f;
    }

    // Bleeding
    result.causesBleed = false;
    result.bleedRate = 0.0f;

    if (result.type == DamageType::Cut || result.type == DamageType::Laceration) {
        result.causesBleed = true;
        result.bleedRate = severityBleedRate(result.severity);
    } else if (result.type == DamageType::CompoundFracture) {
        result.causesBleed = true;
        result.bleedRate = severityBleedRate(result.severity) * 1.5f;
    }

    // Fracture
    result.causesFracture = (result.type == DamageType::Fracture ||
                             result.type == DamageType::CompoundFracture);

    return result;
}

DamageCalculator::DamageResult DamageCalculator::calculateCrushDamage(
    float force, float duration, BodyPartType bodyPart) {

    DamageResult result;
    float totalDamage = force * duration;

    if (totalDamage < 20.0f) {
        result.type = DamageType::Bruise;
        result.severity = SeverityLevel::Minor;
    } else if (totalDamage < 50.0f) {
        result.type = DamageType::DeepBruise;
        result.severity = SeverityLevel::Moderate;
    } else {
        result.type = DamageType::Crush;
        result.severity = totalDamage > 100.0f ? SeverityLevel::Critical : SeverityLevel::Severe;
    }

    result.damageAmount = totalDamage * bodyPartDamageMultiplier(bodyPart) * 0.3f;
    result.bleedRate = 0.0f;
    result.causesBleed = (result.severity >= SeverityLevel::Severe);
    if (result.causesBleed) {
        result.bleedRate = severityBleedRate(result.severity) * 0.5f;
    }
    result.causesFracture = totalDamage > 60.0f;

    return result;
}

DamageCalculator::DamageResult DamageCalculator::calculateJointDamage(
    float stress, float threshold, BodyPartType bodyPart) {

    DamageResult result;
    float ratio = stress / threshold;

    if (ratio < 0.7f) {
        result.type = DamageType::None;
        result.severity = SeverityLevel::None;
        result.damageAmount = 0.0f;
    } else if (ratio < 1.0f) {
        result.type = DamageType::Bruise;
        result.severity = SeverityLevel::Minor;
        result.damageAmount = (ratio - 0.7f) * 20.0f;
    } else if (ratio < 1.5f) {
        result.type = DamageType::Dislocation;
        result.severity = SeverityLevel::Moderate;
        result.damageAmount = 15.0f + (ratio - 1.0f) * 30.0f;
    } else {
        result.type = DamageType::CompoundFracture;
        result.severity = SeverityLevel::Severe;
        result.damageAmount = 30.0f + (ratio - 1.5f) * 40.0f;
    }

    result.bleedRate = 0.0f;
    result.causesBleed = ratio > 1.2f;
    if (result.causesBleed) {
        result.bleedRate = severityBleedRate(result.severity);
    }
    result.causesFracture = ratio > 1.0f;

    return result;
}

SeverityLevel DamageCalculator::classifyImpactSeverity(float impulse, BodyPartType bodyPart) {
    float multiplier = bodyPartDamageMultiplier(bodyPart);
    float effectiveImpulse = impulse * multiplier;

    if (effectiveImpulse < BRUISE_THRESHOLD) return SeverityLevel::None;
    if (effectiveImpulse < CUT_THRESHOLD) return SeverityLevel::Minor;
    if (effectiveImpulse < FRACTURE_THRESHOLD) return SeverityLevel::Moderate;
    if (effectiveImpulse < SEVERE_FRACTURE_THRESHOLD) return SeverityLevel::Severe;
    if (effectiveImpulse < LETHAL_THRESHOLD) return SeverityLevel::Critical;
    return SeverityLevel::Fatal;
}

DamageType DamageCalculator::classifyImpactType(float impulse, float velocity,
                                                  BodyPartType bodyPart, bool isWallHit) {
    float multiplier = bodyPartDamageMultiplier(bodyPart);
    float effectiveImpulse = impulse * multiplier;

    // Head-specific: concussions
    if (bodyPart == BodyPartType::Head && effectiveImpulse > FRACTURE_THRESHOLD * 0.7f) {
        if (effectiveImpulse > SEVERE_FRACTURE_THRESHOLD) {
            return DamageType::CompoundFracture;
        }
        return DamageType::Concussion;
    }

    // High-speed wall impacts cause cuts/lacerations
    if (isWallHit && velocity > 10.0f) {
        if (effectiveImpulse > FRACTURE_THRESHOLD) {
            return DamageType::Laceration;
        }
        return DamageType::Cut;
    }

    // Standard impact classification
    if (effectiveImpulse < BRUISE_THRESHOLD) return DamageType::None;
    if (effectiveImpulse < CUT_THRESHOLD) return DamageType::Bruise;
    if (effectiveImpulse < FRACTURE_THRESHOLD) return DamageType::DeepBruise;
    if (effectiveImpulse < SEVERE_FRACTURE_THRESHOLD) return DamageType::Fracture;
    return DamageType::CompoundFracture;
}

} // namespace sim
