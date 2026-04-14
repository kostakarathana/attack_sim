#pragma once

#include <box2d/box2d.h>
#include <vector>

namespace sim {

struct ContactInfo {
    b2Body* bodyA = nullptr;
    b2Body* bodyB = nullptr;
    b2Vec2 contactPoint;
    b2Vec2 contactNormal;
    float normalImpulse = 0.0f;
    float tangentImpulse = 0.0f;
    void* userDataA = nullptr;
    void* userDataB = nullptr;
};

class CollisionListener : public b2ContactListener {
public:
    CollisionListener();
    ~CollisionListener() override;

    void BeginContact(b2Contact* contact) override;
    void EndContact(b2Contact* contact) override;
    void PostSolve(b2Contact* contact, const b2ContactImpulse* impulse) override;

    void clearFrameData();

    const std::vector<ContactInfo>& getContacts() const { return m_contacts; }
    const std::vector<ContactInfo>& getImpacts() const { return m_impacts; }

private:
    std::vector<ContactInfo> m_contacts;
    std::vector<ContactInfo> m_impacts; // High-impulse contacts
    static constexpr float IMPACT_THRESHOLD = 80.0f;
};

} // namespace sim
