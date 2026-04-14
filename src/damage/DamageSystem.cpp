#include "DamageSystem.h"
#include "ragdoll/BodyPart.h"
#include "physics/PhysicsConversions.h"
#include "math/MathUtils.h"
#include <algorithm>

namespace sim {

DamageSystem::DamageSystem() {
    m_damageCooldown.fill(0.0f);
    m_damageLog.reserve(MAX_LOG_ENTRIES);
}

DamageSystem::~DamageSystem() = default;

void DamageSystem::init() {
    for (int i = 0; i < BODY_PART_COUNT; ++i) {
        m_partHealth[i].init(static_cast<BodyPartType>(i));
    }
}

void DamageSystem::reset() {
    for (auto& health : m_partHealth) {
        health.reset();
    }
    m_totalBloodLoss = 0.0f;
    m_consciousnessLevel = 1.0f;
    m_conscious = true;
    m_alive = true;
    m_gameTime = 0.0f;
    m_damageCooldown.fill(0.0f);
    m_damageLog.clear();
}

void DamageSystem::update(float dt, Ragdoll& ragdoll, const CollisionListener& collisionListener) {
    m_gameTime += dt;

    // Update cooldowns
    for (auto& cd : m_damageCooldown) {
        cd = std::max(0.0f, cd - dt);
    }

    // Process collision damage
    processCollisions(collisionListener, ragdoll);

    // Process joint stress damage
    processJointStress(ragdoll);

    // Update health states
    for (auto& health : m_partHealth) {
        health.update(dt);
    }

    // Blood loss
    updateBloodLoss(dt, ragdoll);

    // Vital status check
    checkVitalStatus();

    // Update ragdoll alive state
    ragdoll.setAlive(m_alive);
}

BodyPartHealth& DamageSystem::getHealth(BodyPartType type) {
    return m_partHealth[static_cast<int>(type)];
}

const BodyPartHealth& DamageSystem::getHealth(BodyPartType type) const {
    return m_partHealth[static_cast<int>(type)];
}

float DamageSystem::getOverallHealthPercent() const {
    float total = 0.0f;
    float maxTotal = 0.0f;
    for (const auto& health : m_partHealth) {
        // Weight vital parts more
        float weight = isVitalPart(health.getType()) ? 2.0f : 1.0f;
        total += health.getCurrentHP() * weight;
        maxTotal += health.getMaxHP() * weight;
    }
    return maxTotal > 0.0f ? total / maxTotal : 0.0f;
}

float DamageSystem::getTotalBloodLoss() const {
    return m_totalBloodLoss;
}

float DamageSystem::getBodyPartHealthPercent(BodyPartType type) const {
    int idx = static_cast<int>(type);
    if (idx < 0 || idx >= BODY_PART_COUNT) return 0.0f;
    const auto& health = m_partHealth[idx];
    return health.getMaxHP() > 0.0f ? health.getCurrentHP() / health.getMaxHP() : 0.0f;
}

int DamageSystem::getTotalInjuryCount() const {
    int count = 0;
    for (const auto& health : m_partHealth) {
        count += health.getInjuryCount();
    }
    return count;
}

std::vector<const Injury*> DamageSystem::getMostSevereInjuries(int maxCount) const {
    std::vector<const Injury*> allInjuries;
    for (const auto& health : m_partHealth) {
        for (const auto& injury : health.getInjuries()) {
            allInjuries.push_back(&injury);
        }
    }

    // Sort by severity (descending), then by damage
    std::sort(allInjuries.begin(), allInjuries.end(),
              [](const Injury* a, const Injury* b) {
                  if (a->severity != b->severity)
                      return static_cast<int>(a->severity) > static_cast<int>(b->severity);
                  return a->damage > b->damage;
              });

    if (static_cast<int>(allInjuries.size()) > maxCount) {
        allInjuries.resize(maxCount);
    }
    return allInjuries;
}

void DamageSystem::processCollisions(const CollisionListener& collisionListener,
                                      Ragdoll& ragdoll) {
    for (const auto& impact : collisionListener.getImpacts()) {
        // Determine which body part was hit
        auto* userDataA = reinterpret_cast<BodyPart::UserData*>(impact.userDataA);
        auto* userDataB = reinterpret_cast<BodyPart::UserData*>(impact.userDataB);

        BodyPart::UserData* bodyPartData = nullptr;
        bool isWall = false;
        bool isGround = false;

        if (userDataA && userDataA->tag == BodyPart::BODY_PART_TAG) {
            bodyPartData = userDataA;
            isWall = (userDataB == nullptr || userDataB->tag != BodyPart::BODY_PART_TAG);
        } else if (userDataB && userDataB->tag == BodyPart::BODY_PART_TAG) {
            bodyPartData = userDataB;
            isWall = true;
        }

        if (!bodyPartData) continue;

        BodyPartType partType = bodyPartData->partType;
        int idx = static_cast<int>(partType);

        // Check cooldown
        if (m_damageCooldown[idx] > 0.0f) continue;

        // Calculate relative velocity
        float relVel = 0.0f;
        if (impact.bodyA && impact.bodyB) {
            b2Vec2 velA = impact.bodyA->GetLinearVelocity();
            b2Vec2 velB = impact.bodyB->GetLinearVelocity();
            relVel = (velA - velB).Length();
        }

        // Determine if ground hit (contact normal pointing up)
        isGround = isWall && impact.contactNormal.y < -0.7f;

        // Calculate damage
        auto result = DamageCalculator::calculateImpactDamage(
            impact.normalImpulse, relVel, partType, isWall, isGround);

        if (result.type == DamageType::None) continue;

        // Apply damage
        m_partHealth[idx].applyDamage(result.damageAmount, result.type);

        // Create injury record
        Injury injury;
        injury.type = result.type;
        injury.severity = result.severity;
        injury.bodyPart = partType;
        injury.damage = result.damageAmount;
        injury.bleedRate = result.bleedRate;
        injury.timeCreated = m_gameTime;
        injury.position = toScreen(impact.contactPoint);
        injury.isBleeding = result.causesBleed;
        injury.isOpen = (result.type == DamageType::Cut ||
                         result.type == DamageType::Laceration ||
                         result.type == DamageType::CompoundFracture);

        // Convert to local position
        if (bodyPartData->part && bodyPartData->part->getBody()) {
            b2Vec2 localPoint = bodyPartData->part->getBody()->GetLocalPoint(impact.contactPoint);
            injury.localPos = Vec2(localPoint.x, localPoint.y);
        }

        m_partHealth[idx].addInjury(injury);

        // Set cooldown
        m_damageCooldown[idx] = DAMAGE_COOLDOWN_TIME;

        // Update body part visual state
        if (bodyPartData->part) {
            bodyPartData->part->setBruiseLevel(m_partHealth[idx].getBruiseLevel());
            bodyPartData->part->setSwelling(m_partHealth[idx].getSwelling());
            bodyPartData->part->setFractured(m_partHealth[idx].hasFracture());

            if (injury.isBleeding) {
                bodyPartData->part->addBleedPoint(injury.localPos, injury.bleedRate);
            }

            bodyPartData->part->addWoundMark(injury.localPos,
                result.damageAmount * 0.05f,
                randomFloat(0.0f, PI * 2.0f),
                result.type);
        }

        // Publish events
        EventBus::instance().publish(DamageEvent{
            partType, result.type, result.severity,
            result.damageAmount, injury.position,
            Vec2(impact.contactNormal.x, impact.contactNormal.y)
        });

        if (injury.isBleeding) {
            float intensity = clampf(result.damageAmount / 50.0f, 0.1f, 1.0f);
            EventBus::instance().publish(BloodSpawnEvent{
                injury.position,
                Vec2(impact.contactNormal.x, impact.contactNormal.y),
                intensity,
                partType
            });
        }

        // Add log entry
        addDamageLogEntry(m_gameTime, partType, result.type,
                          result.damageAmount, injury.getDescription());
    }
}

void DamageSystem::processJointStress(Ragdoll& ragdoll) {
    for (const auto& joint : ragdoll.getJoints()) {
        if (joint.broken || !joint.breakable) continue;

        if (joint.currentStress > joint.breakForce * 0.7f) {
            auto result = DamageCalculator::calculateJointDamage(
                joint.currentStress, joint.breakForce, joint.partB);

            if (result.type != DamageType::None) {
                int idx = static_cast<int>(joint.partB);
                m_partHealth[idx].applyDamage(result.damageAmount, result.type);
            }
        }
    }
}

void DamageSystem::updateBloodLoss(float dt, Ragdoll& ragdoll) {
    float totalBleedRate = 0.0f;
    for (const auto& health : m_partHealth) {
        totalBleedRate += health.getBleedRate();
    }

    float bloodLoss = totalBleedRate * dt;
    m_totalBloodLoss += bloodLoss;
    ragdoll.addBloodLoss(bloodLoss);

    // Blood loss affects consciousness only at extreme levels
    if (m_totalBloodLoss > 5000.0f) {
        m_consciousnessLevel = clampf(1.0f - (m_totalBloodLoss - 5000.0f) / 10000.0f, 0.0f, 1.0f);
    }
}

void DamageSystem::checkVitalStatus() {
    // Check head damage
    const auto& headHealth = m_partHealth[static_cast<int>(BodyPartType::Head)];
    const auto& neckHealth = m_partHealth[static_cast<int>(BodyPartType::Neck)];

    if (headHealth.isDestroyed() || neckHealth.isDestroyed()) {
        m_alive = false;
        m_conscious = false;
        return;
    }

    // Massive blood loss (extremely high threshold)
    if (m_totalBloodLoss > 15000.0f) {
        m_alive = false;
        m_conscious = false;
        return;
    }

    // Consciousness based on head health
    float headPct = headHealth.getHealthPercent();
    if (headPct < 0.2f) {
        m_consciousnessLevel = std::min(m_consciousnessLevel, headPct / 0.2f);
    }

    m_conscious = m_consciousnessLevel > 0.05f;
    m_consciousnessLevel = clampf(m_consciousnessLevel, 0.0f, 1.0f);
}

void DamageSystem::addDamageLogEntry(float time, BodyPartType part, DamageType type,
                                      float amount, const std::string& desc) {
    if (static_cast<int>(m_damageLog.size()) >= MAX_LOG_ENTRIES) {
        m_damageLog.erase(m_damageLog.begin());
    }
    m_damageLog.push_back({time, part, type, amount, desc});
}

} // namespace sim
