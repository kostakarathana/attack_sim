#pragma once

#include "BodyPartHealth.h"
#include "DamageCalculator.h"
#include "Injury.h"
#include "ragdoll/Ragdoll.h"
#include "physics/CollisionListener.h"
#include "core/EventBus.h"
#include "core/Event.h"
#include <array>
#include <vector>

namespace sim {

class DamageSystem {
public:
    DamageSystem();
    ~DamageSystem();

    void init();
    void reset();
    void update(float dt, Ragdoll& ragdoll, const CollisionListener& collisionListener);

    // Health access
    BodyPartHealth& getHealth(BodyPartType type);
    const BodyPartHealth& getHealth(BodyPartType type) const;

    // Overall status
    float getOverallHealthPercent() const;
    float getOverallHealth() const { return getOverallHealthPercent(); }
    float getTotalBloodLoss() const;
    float getConsciousness() const { return m_consciousnessLevel * 100.0f; }
    float getBloodLevel() const { return std::max(0.0f, 100.0f - m_totalBloodLoss); }
    bool isConscious() const { return m_conscious; }
    bool isAlive() const { return m_alive; }
    int getTotalInjuryCount() const;

    // Body part health percentage (0-1)
    float getBodyPartHealthPercent(BodyPartType type) const;

    // Recent damage log
    struct DamageLogEntry {
        float time;
        BodyPartType part;
        DamageType type;
        float amount;
        std::string description;

        std::string getDescription() const { return description; }
    };

    const std::vector<DamageLogEntry>& getDamageLog() const { return m_damageLog; }
    const std::vector<DamageLogEntry>& getRecentInjuries() const { return m_damageLog; }

    // Get most severe injuries for display
    std::vector<const Injury*> getMostSevereInjuries(int maxCount) const;

private:
    void processCollisions(const CollisionListener& collisionListener, Ragdoll& ragdoll);
    void processJointStress(Ragdoll& ragdoll);
    void updateBloodLoss(float dt, Ragdoll& ragdoll);
    void checkVitalStatus();
    void addDamageLogEntry(float time, BodyPartType part, DamageType type,
                           float amount, const std::string& desc);

    std::array<BodyPartHealth, BODY_PART_COUNT> m_partHealth;

    float m_totalBloodLoss = 0.0f;
    float m_consciousnessLevel = 1.0f; // 0-1
    bool m_conscious = true;
    bool m_alive = true;
    float m_gameTime = 0.0f;

    // Damage cooldown per body part to prevent spam
    std::array<float, BODY_PART_COUNT> m_damageCooldown;

    std::vector<DamageLogEntry> m_damageLog;
    static constexpr int MAX_LOG_ENTRIES = 50;
    static constexpr float DAMAGE_COOLDOWN_TIME = 0.4f; // seconds
};

} // namespace sim
