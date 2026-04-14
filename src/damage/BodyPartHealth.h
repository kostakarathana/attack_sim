#pragma once

#include "Injury.h"
#include "ragdoll/BodyPartType.h"
#include <vector>

namespace sim {

class BodyPartHealth {
public:
    BodyPartHealth();

    void init(BodyPartType type);
    void reset();

    void applyDamage(float amount, DamageType damageType);
    void addInjury(const Injury& injury);
    void update(float dt);

    // Health queries
    float getHealthPercent() const { return m_currentHP / m_maxHP; }
    float getCurrentHP() const { return m_currentHP; }
    float getMaxHP() const { return m_maxHP; }
    bool isDestroyed() const { return m_currentHP <= 0.0f; }

    // Damage state
    float getBruiseLevel() const { return m_bruiseLevel; }
    float getSwelling() const { return m_swelling; }
    float getBleedRate() const { return m_bleedRate; }
    bool hasFracture() const { return m_hasFracture; }
    bool hasCompoundFracture() const { return m_hasCompoundFracture; }

    // Injuries
    const std::vector<Injury>& getInjuries() const { return m_injuries; }
    int getInjuryCount() const { return static_cast<int>(m_injuries.size()); }

    SeverityLevel getOverallSeverity() const;
    BodyPartType getType() const { return m_type; }

    // Cumulative tracking
    float getTotalDamageReceived() const { return m_totalDamageReceived; }
    float getTotalBloodLost() const { return m_totalBloodLost; }

private:
    BodyPartType m_type;
    float m_maxHP;
    float m_currentHP;

    float m_bruiseLevel;     // 0-1
    float m_swelling;        // 0-1
    float m_bleedRate;       // Blood loss per second
    bool m_hasFracture;
    bool m_hasCompoundFracture;

    float m_totalDamageReceived;
    float m_totalBloodLost;

    std::vector<Injury> m_injuries;

    void updateBleedRate();
    float getMaxHPForType(BodyPartType type) const;
};

} // namespace sim
