#pragma once

namespace sim {

enum class BodyPartType {
    Head,
    Neck,
    UpperTorso,
    LowerTorso,
    UpperArmLeft,
    UpperArmRight,
    LowerArmLeft,
    LowerArmRight,
    HandLeft,
    HandRight,
    UpperLegLeft,
    UpperLegRight,
    LowerLegLeft,
    LowerLegRight,
    FootLeft,
    FootRight,
    COUNT
};

inline const char* bodyPartName(BodyPartType type) {
    switch (type) {
        case BodyPartType::Head:          return "Head";
        case BodyPartType::Neck:          return "Neck";
        case BodyPartType::UpperTorso:    return "Upper Torso";
        case BodyPartType::LowerTorso:    return "Lower Torso";
        case BodyPartType::UpperArmLeft:  return "Left Upper Arm";
        case BodyPartType::UpperArmRight: return "Right Upper Arm";
        case BodyPartType::LowerArmLeft:  return "Left Forearm";
        case BodyPartType::LowerArmRight: return "Right Forearm";
        case BodyPartType::HandLeft:      return "Left Hand";
        case BodyPartType::HandRight:     return "Right Hand";
        case BodyPartType::UpperLegLeft:  return "Left Thigh";
        case BodyPartType::UpperLegRight: return "Right Thigh";
        case BodyPartType::LowerLegLeft:  return "Left Shin";
        case BodyPartType::LowerLegRight: return "Right Shin";
        case BodyPartType::FootLeft:      return "Left Foot";
        case BodyPartType::FootRight:     return "Right Foot";
        default: return "Unknown";
    }
}

inline bool isVitalPart(BodyPartType type) {
    return type == BodyPartType::Head ||
           type == BodyPartType::Neck ||
           type == BodyPartType::UpperTorso ||
           type == BodyPartType::LowerTorso;
}

inline float bodyPartDamageMultiplier(BodyPartType type) {
    switch (type) {
        case BodyPartType::Head:          return 0.15f;
        case BodyPartType::Neck:          return 0.15f;
        case BodyPartType::UpperTorso:    return 0.08f;
        case BodyPartType::LowerTorso:    return 0.08f;
        case BodyPartType::UpperArmLeft:
        case BodyPartType::UpperArmRight: return 0.06f;
        case BodyPartType::LowerArmLeft:
        case BodyPartType::LowerArmRight: return 0.05f;
        case BodyPartType::HandLeft:
        case BodyPartType::HandRight:     return 0.03f;
        case BodyPartType::UpperLegLeft:
        case BodyPartType::UpperLegRight: return 0.07f;
        case BodyPartType::LowerLegLeft:
        case BodyPartType::LowerLegRight: return 0.06f;
        case BodyPartType::FootLeft:
        case BodyPartType::FootRight:     return 0.03f;
        default: return 0.08f;
    }
}

constexpr int BODY_PART_COUNT = static_cast<int>(BodyPartType::COUNT);

} // namespace sim
