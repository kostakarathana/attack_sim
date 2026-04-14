#include "BodyPartHealth.h"
#include "math/MathUtils.h"
#include <algorithm>

namespace sim {

BodyPartHealth::BodyPartHealth()
    : m_type(BodyPartType::Head)
    , m_maxHP(100.0f)
    , m_currentHP(100.0f)
    , m_bruiseLevel(0.0f)
    , m_swelling(0.0f)
    , m_bleedRate(0.0f)
    , m_hasFracture(false)
    , m_hasCompoundFracture(false)
    , m_totalDamageReceived(0.0f)
    , m_totalBloodLost(0.0f)
{
    m_injuries.reserve(16);
}

void BodyPartHealth::init(BodyPartType type) {
    m_type = type;
    m_maxHP = getMaxHPForType(type);
    m_currentHP = m_maxHP;
}

void BodyPartHealth::reset() {
    m_currentHP = m_maxHP;
    m_bruiseLevel = 0.0f;
    m_swelling = 0.0f;
    m_bleedRate = 0.0f;
    m_hasFracture = false;
    m_hasCompoundFracture = false;
    m_totalDamageReceived = 0.0f;
    m_totalBloodLost = 0.0f;
    m_injuries.clear();
}

void BodyPartHealth::applyDamage(float amount, DamageType damageType) {
    // Multiplier already applied by DamageCalculator
    float actualDamage = amount;

    m_currentHP = std::max(0.0f, m_currentHP - actualDamage);
    m_totalDamageReceived += actualDamage;

    // Update visual state based on damage type
    switch (damageType) {
        case DamageType::Bruise:
            m_bruiseLevel = clampf(m_bruiseLevel + 0.15f, 0.0f, 1.0f);
            m_swelling = clampf(m_swelling + 0.05f, 0.0f, 1.0f);
            break;
        case DamageType::DeepBruise:
            m_bruiseLevel = clampf(m_bruiseLevel + 0.3f, 0.0f, 1.0f);
            m_swelling = clampf(m_swelling + 0.15f, 0.0f, 1.0f);
            break;
        case DamageType::Cut:
        case DamageType::Laceration:
            m_bruiseLevel = clampf(m_bruiseLevel + 0.1f, 0.0f, 1.0f);
            break;
        case DamageType::Fracture:
            m_hasFracture = true;
            m_swelling = clampf(m_swelling + 0.3f, 0.0f, 1.0f);
            m_bruiseLevel = clampf(m_bruiseLevel + 0.4f, 0.0f, 1.0f);
            break;
        case DamageType::CompoundFracture:
            m_hasFracture = true;
            m_hasCompoundFracture = true;
            m_swelling = clampf(m_swelling + 0.5f, 0.0f, 1.0f);
            m_bruiseLevel = clampf(m_bruiseLevel + 0.6f, 0.0f, 1.0f);
            break;
        case DamageType::Crush:
            m_bruiseLevel = clampf(m_bruiseLevel + 0.5f, 0.0f, 1.0f);
            m_swelling = clampf(m_swelling + 0.4f, 0.0f, 1.0f);
            break;
        default:
            break;
    }

    updateBleedRate();
}

void BodyPartHealth::addInjury(const Injury& injury) {
    m_injuries.push_back(injury);

    if (injury.type == DamageType::Fracture || injury.type == DamageType::CompoundFracture) {
        m_hasFracture = true;
        if (injury.type == DamageType::CompoundFracture) {
            m_hasCompoundFracture = true;
        }
    }
}

void BodyPartHealth::update(float dt) {
    // Blood loss over time from bleeding injuries
    if (m_bleedRate > 0.0f) {
        float bloodLoss = m_bleedRate * dt;
        m_totalBloodLost += bloodLoss;
    }

    // Swelling slowly increases after damage
    // (already applied in applyDamage but could persist)
}

void BodyPartHealth::updateBleedRate() {
    m_bleedRate = 0.0f;
    for (const auto& injury : m_injuries) {
        if (injury.isBleeding) {
            m_bleedRate += injury.bleedRate;
        }
    }
}

SeverityLevel BodyPartHealth::getOverallSeverity() const {
    float healthPercent = getHealthPercent();

    if (healthPercent > 0.9f && m_injuries.empty()) return SeverityLevel::None;
    if (healthPercent > 0.7f && !m_hasFracture) return SeverityLevel::Minor;
    if (healthPercent > 0.4f && !m_hasCompoundFracture) return SeverityLevel::Moderate;
    if (healthPercent > 0.15f) return SeverityLevel::Severe;
    if (healthPercent > 0.0f) return SeverityLevel::Critical;
    return SeverityLevel::Fatal;
}

float BodyPartHealth::getMaxHPForType(BodyPartType type) const {
    switch (type) {
        case BodyPartType::Head:          return 50000.0f;
        case BodyPartType::Neck:          return 40000.0f;
        case BodyPartType::UpperTorso:    return 80000.0f;
        case BodyPartType::LowerTorso:    return 60000.0f;
        case BodyPartType::UpperArmLeft:
        case BodyPartType::UpperArmRight: return 40000.0f;
        case BodyPartType::LowerArmLeft:
        case BodyPartType::LowerArmRight: return 35000.0f;
        case BodyPartType::HandLeft:
        case BodyPartType::HandRight:     return 20000.0f;
        case BodyPartType::UpperLegLeft:
        case BodyPartType::UpperLegRight: return 50000.0f;
        case BodyPartType::LowerLegLeft:
        case BodyPartType::LowerLegRight: return 40000.0f;
        case BodyPartType::FootLeft:
        case BodyPartType::FootRight:     return 25000.0f;
        default: return 50000.0f;
    }
}

} // namespace sim
