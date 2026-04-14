#include "BehaviorSystem.h"
#include "ragdoll/Ragdoll.h"
#include "ragdoll/BodyPart.h"
#include "damage/DamageSystem.h"
#include "physics/PhysicsWorld.h"
#include "room/Room.h"
#include "math/MathUtils.h"
#include <cmath>
#include <algorithm>

namespace sim {

void BehaviorSystem::init(Ragdoll* ragdoll, PhysicsWorld* physics, const Room* room) {
    m_ragdoll = ragdoll;
    m_physics = physics;
    m_room = room;
    reset();
}

void BehaviorSystem::reset() {
    m_emotionalState = EmotionalState::Calm;
    m_currentAction = BehaviorAction::Idle;
    m_expression = {};
    m_fear = 0.0f;
    m_pain = 0.0f;
    m_adrenaline = 0.0f;
    m_stamina = 1.0f;
    m_stunTimer = 0.0f;
    m_panicTimer = 0.0f;
    m_actionTimer = 0.0f;
    m_gameTime = 0.0f;
    m_totalDamageReceived = 0.0f;
    m_hitCount = 0;
    m_isGrabbed = false;
    m_wasGrabbedRecently = false;
    m_fleeDirection = 1;
}

void BehaviorSystem::update(float dt, const DamageSystem& damage) {
    if (!m_ragdoll) return;
    m_gameTime += dt;
    m_actionTimer += dt;
    m_breathTimer += dt;
    m_currentDamage = &damage;

    // Update grab state
    if (m_wasGrabbedRecently) {
        m_grabReleaseTimer -= dt;
        if (m_grabReleaseTimer <= 0) m_wasGrabbedRecently = false;
    }

    // Update stun timer
    if (m_stunTimer > 0) {
        m_stunTimer -= dt;
    }

    updateEmotionalState(dt, damage);
    updateBehaviorAction(dt);
    updateFacialExpression(dt);

    // Only apply motor forces if conscious and not being grabbed
    if (isConscious() && !m_isGrabbed) {
        applyMotorForces(dt);
    }

    m_currentDamage = nullptr;
}

float BehaviorSystem::calculateOverallPain(const DamageSystem& damage) const {
    float totalPain = 0.0f;
    for (int i = 0; i < BODY_PART_COUNT; ++i) {
        auto type = static_cast<BodyPartType>(i);
        float hp = damage.getBodyPartHealthPercent(type);
        float partPain = (1.0f - hp);
        // Vital parts hurt more psychologically
        if (isVitalPart(type)) partPain *= 2.0f;
        totalPain += partPain;
    }
    return std::min(1.0f, totalPain / 5.0f); // normalize
}

bool BehaviorSystem::canWalk(const DamageSystem& damage) const {
    float leftLeg = damage.getBodyPartHealthPercent(BodyPartType::UpperLegLeft) *
                    damage.getBodyPartHealthPercent(BodyPartType::LowerLegLeft);
    float rightLeg = damage.getBodyPartHealthPercent(BodyPartType::UpperLegRight) *
                     damage.getBodyPartHealthPercent(BodyPartType::LowerLegRight);
    // Can walk if at least one leg is functional enough
    return (leftLeg > 0.15f || rightLeg > 0.15f) && m_pain < 0.85f;
}

bool BehaviorSystem::canStand(const DamageSystem& damage) const {
    float leftLeg = damage.getBodyPartHealthPercent(BodyPartType::UpperLegLeft) *
                    damage.getBodyPartHealthPercent(BodyPartType::LowerLegLeft);
    float rightLeg = damage.getBodyPartHealthPercent(BodyPartType::UpperLegRight) *
                     damage.getBodyPartHealthPercent(BodyPartType::LowerLegRight);
    return (leftLeg > 0.05f || rightLeg > 0.05f) && m_pain < 0.95f;
}

int BehaviorSystem::chooseFleeDirection() const {
    if (!m_ragdoll || !m_room) return 1;
    auto* torso = m_ragdoll->getBodyPart(BodyPartType::UpperTorso);
    if (!torso) return 1;

    Vec2 pos = torso->getPosition();
    float roomCenterX = (m_room->getLeft() + m_room->getRight()) / 2.0f;

    // Flee away from center, toward nearest wall
    // But if already near a wall, flee the other direction
    float distToLeft = pos.x - m_room->getLeft();
    float distToRight = m_room->getRight() - pos.x;

    if (distToLeft < 100) return 1;  // near left wall, go right
    if (distToRight < 100) return -1; // near right wall, go left

    // Otherwise flee away from where they were grabbed
    return (pos.x > roomCenterX) ? 1 : -1;
}

void BehaviorSystem::updateEmotionalState(float dt, const DamageSystem& damage) {
    // Calculate pain from actual injuries
    float currentPain = calculateOverallPain(damage);
    m_pain = lerpf(m_pain, currentPain, dt * 3.0f);

    // Fear builds from pain, hits, and being grabbed
    float targetFear = 0.0f;
    if (m_hitCount > 0) targetFear += 0.2f;
    if (m_hitCount > 3) targetFear += 0.3f;
    if (m_pain > 0.2f) targetFear += m_pain * 0.5f;
    if (m_wasGrabbedRecently) targetFear += 0.4f;
    if (m_isGrabbed) targetFear += 0.6f;
    targetFear = std::min(1.0f, targetFear);

    float fearRate = (targetFear > m_fear) ? FEAR_BUILDUP_RATE : FEAR_DECAY_RATE;
    m_fear = lerpf(m_fear, targetFear, dt * fearRate * 10.0f);

    // Adrenaline surges from sudden pain
    if (m_pain > 0.3f && m_adrenaline < 0.5f) {
        m_adrenaline = std::min(1.0f, m_adrenaline + dt * 0.5f);
    }
    m_adrenaline = std::max(0.0f, m_adrenaline - dt * 0.05f);

    // Stamina depletes when active
    if (m_currentAction == BehaviorAction::FleeLeft ||
        m_currentAction == BehaviorAction::FleeRight ||
        m_currentAction == BehaviorAction::Crawl) {
        m_stamina = std::max(0.0f, m_stamina - dt * 0.08f);
    } else {
        m_stamina = std::min(1.0f, m_stamina + dt * 0.02f);
    }

    // Determine emotional state
    if (!damage.isAlive()) {
        m_emotionalState = EmotionalState::Dead;
    } else if (!damage.isConscious() || m_pain > 0.95f) {
        m_emotionalState = EmotionalState::Unconscious;
    } else if (m_stunTimer > 0) {
        m_emotionalState = EmotionalState::Stunned;
    } else if (m_pain > 0.7f) {
        m_emotionalState = EmotionalState::Agonizing;
    } else if (m_pain > 0.4f) {
        m_emotionalState = EmotionalState::InPain;
    } else if (m_fear > 0.7f) {
        m_emotionalState = EmotionalState::Panicked;
    } else if (m_fear > 0.3f) {
        m_emotionalState = EmotionalState::Afraid;
    } else if (m_fear > 0.1f || m_isGrabbed) {
        m_emotionalState = EmotionalState::Nervous;
    } else {
        m_emotionalState = EmotionalState::Calm;
    }
}

void BehaviorSystem::updateBehaviorAction(float dt) {
    BehaviorAction newAction = m_currentAction;

    switch (m_emotionalState) {
        case EmotionalState::Dead:
        case EmotionalState::Unconscious:
            newAction = BehaviorAction::None;
            break;

        case EmotionalState::Stunned:
            newAction = BehaviorAction::Stagger;
            break;

        case EmotionalState::Agonizing:
            if (m_currentDamage && canStand(*m_currentDamage)) {
                newAction = BehaviorAction::Writhe;
            } else {
                newAction = BehaviorAction::CurlUp;
            }
            break;

        case EmotionalState::InPain:
            newAction = BehaviorAction::GuardWound;
            break;

        case EmotionalState::Panicked:
            if (m_currentDamage && canWalk(*m_currentDamage)) {
                m_fleeDirection = chooseFleeDirection();
                newAction = (m_fleeDirection > 0) ? BehaviorAction::FleeRight : BehaviorAction::FleeLeft;
            } else {
                newAction = BehaviorAction::Crawl;
            }
            break;

        case EmotionalState::Afraid:
            if (m_currentDamage && canWalk(*m_currentDamage)) {
                m_fleeDirection = chooseFleeDirection();
                newAction = (m_fleeDirection > 0) ? BehaviorAction::FleeRight : BehaviorAction::FleeLeft;
            } else {
                newAction = BehaviorAction::GuardWound;
            }
            break;

        case EmotionalState::Nervous:
            newAction = BehaviorAction::LookAround;
            break;

        case EmotionalState::Calm:
        default:
            newAction = BehaviorAction::Idle;
            break;
    }

    if (newAction != m_currentAction) {
        m_currentAction = newAction;
        m_actionTimer = 0.0f;
    }
}

void BehaviorSystem::updateFacialExpression(float dt) {
    switch (m_emotionalState) {
        case EmotionalState::Calm:
            m_expression.eyeOpenness = lerpf(m_expression.eyeOpenness, 1.0f, dt * 3.0f);
            m_expression.browAngle = lerpf(m_expression.browAngle, 0.0f, dt * 2.0f);
            m_expression.mouthOpenness = lerpf(m_expression.mouthOpenness, 0.0f, dt * 3.0f);
            m_expression.mouthCurve = 0.0f;
            m_expression.isCrying = false;
            m_expression.isGrimacing = false;
            break;

        case EmotionalState::Nervous:
            m_expression.eyeOpenness = lerpf(m_expression.eyeOpenness, 1.2f, dt * 4.0f);
            m_expression.browAngle = lerpf(m_expression.browAngle, 0.3f, dt * 3.0f);
            m_expression.mouthOpenness = 0.0f;
            m_expression.mouthCurve = -0.2f;
            break;

        case EmotionalState::Afraid:
            m_expression.eyeOpenness = lerpf(m_expression.eyeOpenness, 1.4f, dt * 5.0f);
            m_expression.browAngle = lerpf(m_expression.browAngle, 0.6f, dt * 4.0f);
            m_expression.mouthOpenness = lerpf(m_expression.mouthOpenness, 0.3f, dt * 3.0f);
            m_expression.mouthCurve = -0.5f;
            m_expression.isCrying = (m_fear > 0.5f);
            break;

        case EmotionalState::Panicked:
            m_expression.eyeOpenness = 1.5f;
            m_expression.browAngle = 0.8f;
            m_expression.mouthOpenness = lerpf(m_expression.mouthOpenness, 0.7f, dt * 6.0f);
            m_expression.mouthCurve = -0.8f;
            m_expression.isCrying = true;
            m_expression.headShake = 0.5f;
            break;

        case EmotionalState::InPain:
            m_expression.eyeOpenness = lerpf(m_expression.eyeOpenness, 0.3f, dt * 5.0f);
            m_expression.browAngle = -0.6f;
            m_expression.mouthOpenness = lerpf(m_expression.mouthOpenness, 0.4f, dt * 4.0f);
            m_expression.mouthCurve = -0.7f;
            m_expression.isGrimacing = true;
            m_expression.teethClenched = true;
            break;

        case EmotionalState::Stunned:
            m_expression.eyeOpenness = 0.6f + randomFloat(-0.2f, 0.2f);
            m_expression.browAngle = 0.0f;
            m_expression.mouthOpenness = 0.2f;
            m_expression.mouthCurve = 0.0f;
            break;

        case EmotionalState::Agonizing:
            m_expression.eyeOpenness = 0.1f + 0.3f * std::abs(std::sin(m_gameTime * 4.0f));
            m_expression.browAngle = -0.9f;
            m_expression.mouthOpenness = 0.8f + 0.2f * std::sin(m_gameTime * 3.0f);
            m_expression.mouthCurve = -1.0f;
            m_expression.isCrying = true;
            m_expression.isGrimacing = true;
            m_expression.teethClenched = false; // screaming
            m_expression.headShake = 0.3f;
            break;

        case EmotionalState::Unconscious:
            m_expression.eyeOpenness = lerpf(m_expression.eyeOpenness, 0.0f, dt * 2.0f);
            m_expression.browAngle = 0.0f;
            m_expression.mouthOpenness = lerpf(m_expression.mouthOpenness, 0.15f, dt);
            m_expression.mouthCurve = 0.0f;
            m_expression.isCrying = false;
            m_expression.isGrimacing = false;
            break;

        case EmotionalState::Dead:
            m_expression.eyeOpenness = 0.4f; // half open, lifeless
            m_expression.browAngle = 0.0f;
            m_expression.mouthOpenness = 0.3f;
            m_expression.mouthCurve = 0.0f;
            m_expression.isCrying = false;
            break;
    }
}

void BehaviorSystem::applyMotorForces(float dt) {
    switch (m_currentAction) {
        case BehaviorAction::Idle:
            applyStandingBalance(dt);
            break;
        case BehaviorAction::LookAround:
            applyStandingBalance(dt);
            break;
        case BehaviorAction::FleeLeft:
        case BehaviorAction::FleeRight:
            applyFleeingForces(dt);
            break;
        case BehaviorAction::GuardWound:
            applyGuardingPose(dt);
            applyStandingBalance(dt);
            break;
        case BehaviorAction::Crawl:
            applyCrawling(dt);
            break;
        case BehaviorAction::Stagger:
            // Weak attempt to keep upright
            applyStandingBalance(dt * 0.3f);
            break;
        case BehaviorAction::CurlUp:
            applyPainReaction(dt);
            break;
        case BehaviorAction::Flinch:
        case BehaviorAction::Writhe:
            applyPainReaction(dt);
            break;
        default:
            break;
    }
}

void BehaviorSystem::applyStandingBalance(float dt) {
    if (!m_ragdoll) return;

    auto* torso = m_ragdoll->getBodyPart(BodyPartType::UpperTorso);
    if (!torso || !torso->getBody()) return;

    b2Body* torsoBody = torso->getBody();
    float angle = torsoBody->GetAngle();

    // Try to keep torso upright (angle ~0)
    float strength = MOTOR_STRENGTH_BASE * (1.0f - m_pain * 0.5f) * m_stamina;
    float corrective = -angle * strength * dt;
    corrective = std::clamp(corrective, -50.0f, 50.0f);
    torsoBody->ApplyTorque(corrective, true);

    // Keep head roughly aligned with torso
    auto* head = m_ragdoll->getBodyPart(BodyPartType::Head);
    if (head && head->getBody()) {
        float headAngle = head->getBody()->GetAngle();
        float headCorrection = -(headAngle - angle) * strength * 0.5f * dt;
        headCorrection = std::clamp(headCorrection, -20.0f, 20.0f);
        head->getBody()->ApplyTorque(headCorrection, true);
    }

    // Anti-gravity assist on legs to help stand
    auto* upperLegL = m_ragdoll->getBodyPart(BodyPartType::UpperLegLeft);
    auto* upperLegR = m_ragdoll->getBodyPart(BodyPartType::UpperLegRight);
    float legAssist = strength * 0.01f;
    if (upperLegL && upperLegL->getBody()) {
        float legAngle = upperLegL->getBody()->GetAngle();
        upperLegL->getBody()->ApplyTorque(-legAngle * legAssist, true);
    }
    if (upperLegR && upperLegR->getBody()) {
        float legAngle = upperLegR->getBody()->GetAngle();
        upperLegR->getBody()->ApplyTorque(-legAngle * legAssist, true);
    }
}

void BehaviorSystem::applyFleeingForces(float dt) {
    if (!m_ragdoll) return;

    auto* torso = m_ragdoll->getBodyPart(BodyPartType::UpperTorso);
    auto* lowerTorso = m_ragdoll->getBodyPart(BodyPartType::LowerTorso);
    if (!torso || !torso->getBody()) return;

    // Keep upright while fleeing
    applyStandingBalance(dt * 0.8f);

    float speed = FLEE_SPEED * (0.5f + m_adrenaline * 0.5f) * m_stamina;
    float dir = (m_currentAction == BehaviorAction::FleeRight) ? 1.0f : -1.0f;

    // Apply horizontal force to torso
    b2Vec2 force(dir * speed * 50.0f * dt, 0);
    torso->getBody()->ApplyForceToCenter(force, true);
    if (lowerTorso && lowerTorso->getBody()) {
        lowerTorso->getBody()->ApplyForceToCenter(force, true);
    }

    // Lean slightly in direction of movement
    float targetLean = dir * 0.15f;
    float leanForce = (targetLean - torso->getBody()->GetAngle()) * 30.0f * dt;
    torso->getBody()->ApplyTorque(leanForce, true);

    // Simulate leg cycling for running
    float cyclePhase = std::fmod(m_gameTime * 8.0f, TAU);
    auto applyLegCycle = [&](BodyPartType upperType, BodyPartType lowerType, float phase) {
        auto* upper = m_ragdoll->getBodyPart(upperType);
        auto* lower = m_ragdoll->getBodyPart(lowerType);
        if (!upper || !lower || !upper->getBody() || !lower->getBody()) return;

        float targetUpper = std::sin(phase) * 0.4f * dir;
        float targetLower = std::max(0.0f, std::sin(phase + 1.0f)) * 0.6f;

        float upperTorque = (targetUpper - upper->getBody()->GetAngle()) * speed * 20.0f * dt;
        float lowerTorque = (targetLower - lower->getBody()->GetAngle()) * speed * 15.0f * dt;

        upper->getBody()->ApplyTorque(std::clamp(upperTorque, -30.0f, 30.0f), true);
        lower->getBody()->ApplyTorque(std::clamp(lowerTorque, -20.0f, 20.0f), true);
    };

    applyLegCycle(BodyPartType::UpperLegLeft, BodyPartType::LowerLegLeft, cyclePhase);
    applyLegCycle(BodyPartType::UpperLegRight, BodyPartType::LowerLegRight, cyclePhase + PI);

    // Arm pumping
    float armPhase = cyclePhase;
    auto applyArmSwing = [&](BodyPartType upperType, float phase) {
        auto* arm = m_ragdoll->getBodyPart(upperType);
        if (!arm || !arm->getBody()) return;
        float targetAngle = std::sin(phase) * 0.5f * dir;
        float torque = (targetAngle - arm->getBody()->GetAngle()) * speed * 10.0f * dt;
        arm->getBody()->ApplyTorque(std::clamp(torque, -15.0f, 15.0f), true);
    };
    applyArmSwing(BodyPartType::UpperArmLeft, armPhase + PI);
    applyArmSwing(BodyPartType::UpperArmRight, armPhase);
}

void BehaviorSystem::applyPainReaction(float dt) {
    if (!m_ragdoll) return;

    // In extreme pain: curl up, protect head
    auto* head = m_ragdoll->getBodyPart(BodyPartType::Head);
    auto* upperArmL = m_ragdoll->getBodyPart(BodyPartType::UpperArmLeft);
    auto* upperArmR = m_ragdoll->getBodyPart(BodyPartType::UpperArmRight);
    auto* lowerArmL = m_ragdoll->getBodyPart(BodyPartType::LowerArmLeft);
    auto* lowerArmR = m_ragdoll->getBodyPart(BodyPartType::LowerArmRight);

    float strength = 30.0f * (1.0f - m_pain * 0.3f);

    // Pull arms toward head (protective pose)
    if (head && head->getBody()) {
        b2Vec2 headPos = head->getBody()->GetPosition();
        auto pullToward = [&](BodyPart* part) {
            if (!part || !part->getBody()) return;
            b2Vec2 partPos = part->getBody()->GetPosition();
            b2Vec2 dir = headPos - partPos;
            float len = dir.Length();
            if (len > 0.1f) {
                dir *= (1.0f / len);
                part->getBody()->ApplyForceToCenter(b2Vec2(dir.x * strength, dir.y * strength), true);
            }
        };
        pullToward(upperArmL);
        pullToward(upperArmR);
        pullToward(lowerArmL);
        pullToward(lowerArmR);
    }

    // Writhing - periodic torso twisting
    if (m_currentAction == BehaviorAction::Writhe) {
        auto* torso = m_ragdoll->getBodyPart(BodyPartType::UpperTorso);
        if (torso && torso->getBody()) {
            float writhe = std::sin(m_gameTime * 5.0f) * 15.0f;
            torso->getBody()->ApplyTorque(writhe, true);
        }
    }
}

void BehaviorSystem::applyGuardingPose(float dt) {
    if (!m_ragdoll) return;

    // Move arms toward the most injured body part
    auto* injuredPart = m_ragdoll->getBodyPart(m_mostInjuredPart);
    if (!injuredPart || !injuredPart->getBody()) return;

    b2Vec2 guardPos = injuredPart->getBody()->GetPosition();
    float strength = 20.0f * m_pain;

    auto moveArmTo = [&](BodyPartType armType) {
        auto* arm = m_ragdoll->getBodyPart(armType);
        if (!arm || !arm->getBody()) return;
        b2Vec2 armPos = arm->getBody()->GetPosition();
        b2Vec2 dir = guardPos - armPos;
        float len = dir.Length();
        if (len > 0.05f) {
            dir *= (1.0f / len);
            arm->getBody()->ApplyForceToCenter(b2Vec2(dir.x * strength, dir.y * strength), true);
        }
    };

    moveArmTo(BodyPartType::LowerArmLeft);
    moveArmTo(BodyPartType::LowerArmRight);
    moveArmTo(BodyPartType::HandLeft);
    moveArmTo(BodyPartType::HandRight);
}

void BehaviorSystem::applyCrawling(float dt) {
    if (!m_ragdoll) return;

    float dir = static_cast<float>(m_fleeDirection);
    float crawlStrength = 15.0f * m_stamina * (0.5f + m_adrenaline * 0.5f);

    // Apply forward force to arms (pulling along ground)
    auto* lowerArmL = m_ragdoll->getBodyPart(BodyPartType::LowerArmLeft);
    auto* lowerArmR = m_ragdoll->getBodyPart(BodyPartType::LowerArmRight);

    float armPhase = std::fmod(m_gameTime * 3.0f, TAU);

    if (lowerArmL && lowerArmL->getBody()) {
        float pull = std::max(0.0f, std::sin(armPhase)) * crawlStrength;
        lowerArmL->getBody()->ApplyForceToCenter(b2Vec2(dir * pull, -pull * 0.3f), true);
    }
    if (lowerArmR && lowerArmR->getBody()) {
        float pull = std::max(0.0f, std::sin(armPhase + PI)) * crawlStrength;
        lowerArmR->getBody()->ApplyForceToCenter(b2Vec2(dir * pull, -pull * 0.3f), true);
    }
}

void BehaviorSystem::onGrabbed() {
    m_isGrabbed = true;
    m_fear = std::min(1.0f, m_fear + 0.3f);
}

void BehaviorSystem::onReleased() {
    m_isGrabbed = false;
    m_wasGrabbedRecently = true;
    m_grabReleaseTimer = 3.0f;
}

void BehaviorSystem::onImpact(float impulse, BodyPartType hitPart) {
    m_hitCount++;
    m_totalDamageReceived += impulse;
    m_lastImpactTime = m_gameTime;

    // Stun from strong hits
    if (impulse > PAIN_THRESHOLD_HIGH) {
        m_stunTimer = std::min(3.0f, impulse * 0.02f);
    }

    // Instant fear spike
    m_fear = std::min(1.0f, m_fear + impulse * 0.01f);

    // Adrenaline surge
    m_adrenaline = std::min(1.0f, m_adrenaline + 0.3f);

    // Track most injured part
    m_mostInjuredPart = hitPart;

    // Choose flee direction away from impact
    m_fleeDirection = chooseFleeDirection();
}

} // namespace sim
