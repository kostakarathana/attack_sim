#include "CollisionListener.h"

namespace sim {

CollisionListener::CollisionListener() {
    m_contacts.reserve(64);
    m_impacts.reserve(16);
}

CollisionListener::~CollisionListener() = default;

void CollisionListener::BeginContact(b2Contact* contact) {
    // Contacts tracked via PostSolve for impulse data
}

void CollisionListener::EndContact(b2Contact* contact) {
    // No action needed
}

void CollisionListener::PostSolve(b2Contact* contact, const b2ContactImpulse* impulse) {
    float maxImpulse = 0.0f;
    float maxTangent = 0.0f;
    for (int i = 0; i < impulse->count; ++i) {
        maxImpulse = std::max(maxImpulse, impulse->normalImpulses[i]);
        maxTangent = std::max(maxTangent, std::abs(impulse->tangentImpulses[i]));
    }

    if (maxImpulse < 0.1f) return; // Ignore trivial contacts

    b2WorldManifold worldManifold;
    contact->GetWorldManifold(&worldManifold);

    b2Fixture* fixtureA = contact->GetFixtureA();
    b2Fixture* fixtureB = contact->GetFixtureB();

    ContactInfo info;
    info.bodyA = fixtureA->GetBody();
    info.bodyB = fixtureB->GetBody();
    info.contactPoint = worldManifold.points[0];
    info.contactNormal = worldManifold.normal;
    info.normalImpulse = maxImpulse;
    info.tangentImpulse = maxTangent;
    info.userDataA = reinterpret_cast<void*>(fixtureA->GetUserData().pointer);
    info.userDataB = reinterpret_cast<void*>(fixtureB->GetUserData().pointer);

    m_contacts.push_back(info);

    if (maxImpulse >= IMPACT_THRESHOLD) {
        m_impacts.push_back(info);
    }
}

void CollisionListener::clearFrameData() {
    m_contacts.clear();
    m_impacts.clear();
}

} // namespace sim
