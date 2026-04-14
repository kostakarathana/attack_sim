#pragma once

#include "BehaviorState.h"
#include "ragdoll/BodyPartType.h"
#include "math/Vec2.h"
#include "core/Constants.h"
#include <box2d/box2d.h>

namespace sim {

class Ragdoll;
class DamageSystem;
class PhysicsWorld;
class Room;

// AI controller that gives the ragdoll human-like reactions:
// pain responses, fear, self-preservation instinct, fleeing behavior
class BehaviorSystem {
public:
    BehaviorSystem() = default;

    void init(Ragdoll* ragdoll, PhysicsWorld* physics, const Room* room);
    void reset();
    void update(float dt, const DamageSystem& damage);

    // State queries
    EmotionalState getEmotionalState() const { return m_emotionalState; }
    BehaviorAction getCurrentAction() const { return m_currentAction; }
    float getFearLevel() const { return m_fear; }
    float getPainLevel() const { return m_pain; }
    float getAdrenaline() const { return m_adrenaline; }
    float getStamina() const { return m_stamina; }
    bool isConscious() const { return m_emotionalState != EmotionalState::Unconscious &&
                                       m_emotionalState != EmotionalState::Dead; }
    bool isBeingGrabbed() const { return m_isGrabbed; }

    // External triggers
    void onGrabbed();
    void onReleased();
    void onImpact(float impulse, BodyPartType hitPart);

    // Expression data for renderer
    struct FacialExpression {
        float eyeOpenness = 1.0f;     // 0=closed, 1=normal, 1.5=wide
        float browAngle = 0.0f;       // -1=sad, 0=neutral, 1=angry/scared
        float mouthOpenness = 0.0f;   // 0=closed, 1=fully open
        float mouthCurve = 0.0f;      // -1=frown, 0=neutral, 1=smile (never smiles here)
        bool isCrying = false;
        bool isGrimacing = false;
        bool teethClenched = false;
        float headShake = 0.0f;       // Shaking head intensity
    };

    const FacialExpression& getExpression() const { return m_expression; }

private:
    void updateEmotionalState(float dt, const DamageSystem& damage);
    void updateBehaviorAction(float dt);
    void updateFacialExpression(float dt);
    void applyMotorForces(float dt);
    void applyFleeingForces(float dt);
    void applyPainReaction(float dt);
    void applyGuardingPose(float dt);
    void applyCrawling(float dt);
    void applyStandingBalance(float dt);

    float calculateOverallPain(const DamageSystem& damage) const;
    bool canWalk(const DamageSystem& damage) const;
    bool canStand(const DamageSystem& damage) const;
    int chooseFleeDirection() const;

    void applyMotorToJoint(b2Body* bodyA, b2Body* bodyB, float targetAngle, float strength);

    Ragdoll* m_ragdoll = nullptr;
    PhysicsWorld* m_physics = nullptr;
    const Room* m_room = nullptr;
    const DamageSystem* m_currentDamage = nullptr; // valid only during update()

    EmotionalState m_emotionalState = EmotionalState::Calm;
    BehaviorAction m_currentAction = BehaviorAction::Idle;
    FacialExpression m_expression;

    // Emotional meters (0-1)
    float m_fear = 0.0f;
    float m_pain = 0.0f;
    float m_adrenaline = 0.0f;
    float m_stamina = 1.0f;
    float m_stunTimer = 0.0f;
    float m_panicTimer = 0.0f;
    float m_actionTimer = 0.0f;
    float m_breathTimer = 0.0f;
    float m_shakeTimer = 0.0f;

    float m_totalDamageReceived = 0.0f;
    int m_hitCount = 0;
    float m_lastImpactTime = 0.0f;
    float m_gameTime = 0.0f;

    BodyPartType m_mostInjuredPart = BodyPartType::UpperTorso;
    int m_fleeDirection = 1; // 1=right, -1=left

    bool m_isGrabbed = false;
    bool m_wasGrabbedRecently = false;
    float m_grabReleaseTimer = 0.0f;
};

} // namespace sim
