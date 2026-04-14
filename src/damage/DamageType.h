#pragma once

namespace sim {

enum class DamageType {
    None,
    Bruise,           // Light impact - surface tissue damage
    DeepBruise,       // Moderate impact - deep tissue damage
    Cut,              // Sharp/scraping contact
    Laceration,       // Severe cut with tearing
    Fracture,         // Bone crack
    CompoundFracture, // Bone break with displacement
    Dislocation,      // Joint displacement
    Concussion,       // Head impact - brain trauma
    InternalBleeding, // Organ damage
    Crush,            // Compression injury
    COUNT
};

enum class SeverityLevel {
    None,
    Minor,    // Cosmetic damage, no functional impairment
    Moderate, // Visible damage, slight impairment
    Severe,   // Significant damage, major impairment
    Critical, // Life-threatening damage
    Fatal     // Lethal damage
};

inline const char* damageTypeName(DamageType type) {
    switch (type) {
        case DamageType::None:             return "None";
        case DamageType::Bruise:           return "Bruise";
        case DamageType::DeepBruise:       return "Deep Bruise";
        case DamageType::Cut:              return "Cut";
        case DamageType::Laceration:       return "Laceration";
        case DamageType::Fracture:         return "Fracture";
        case DamageType::CompoundFracture: return "Compound Fracture";
        case DamageType::Dislocation:      return "Dislocation";
        case DamageType::Concussion:       return "Concussion";
        case DamageType::InternalBleeding: return "Internal Bleeding";
        case DamageType::Crush:            return "Crush Injury";
        default: return "Unknown";
    }
}

inline const char* severityName(SeverityLevel level) {
    switch (level) {
        case SeverityLevel::None:     return "None";
        case SeverityLevel::Minor:    return "Minor";
        case SeverityLevel::Moderate: return "Moderate";
        case SeverityLevel::Severe:   return "Severe";
        case SeverityLevel::Critical: return "Critical";
        case SeverityLevel::Fatal:    return "Fatal";
        default: return "Unknown";
    }
}

inline float severityBleedRate(SeverityLevel level) {
    switch (level) {
        case SeverityLevel::None:     return 0.0f;
        case SeverityLevel::Minor:    return 0.02f;
        case SeverityLevel::Moderate: return 0.08f;
        case SeverityLevel::Severe:   return 0.2f;
        case SeverityLevel::Critical: return 0.5f;
        case SeverityLevel::Fatal:    return 1.0f;
        default: return 0.0f;
    }
}

} // namespace sim
