#include "BodyPart.h"
#include "physics/PhysicsConversions.h"
#include <algorithm>

namespace sim {

BodyPart::BodyPart() = default;
BodyPart::~BodyPart() = default;

void BodyPart::init(BodyPartType type, b2Body* body, float width, float height, bool isCircle) {
    m_type = type;
    m_body = body;
    m_width = width;
    m_height = height;
    m_isCircle = isCircle;

    m_userData.tag = BODY_PART_TAG;
    m_userData.partType = type;
    m_userData.part = this;

    m_bleedPoints.reserve(8);
    m_woundMarks.reserve(16);
}

Vec2 BodyPart::getPosition() const {
    if (!m_body) return {};
    b2Vec2 pos = m_body->GetPosition();
    return toScreen(pos);
}

float BodyPart::getAngle() const {
    return m_body ? m_body->GetAngle() : 0.0f;
}

Vec2 BodyPart::getWorldCenter() const {
    if (!m_body) return {};
    return toScreen(m_body->GetWorldCenter());
}

Vec2 BodyPart::getLinearVelocity() const {
    if (!m_body) return {};
    b2Vec2 vel = m_body->GetLinearVelocity();
    return Vec2(vel.x, vel.y);
}

float BodyPart::getAngularVelocity() const {
    return m_body ? m_body->GetAngularVelocity() : 0.0f;
}

void BodyPart::addBleedPoint(Vec2 localPos, float intensity) {
    // Limit bleed points
    if (m_bleedPoints.size() >= 8) {
        // Remove oldest
        m_bleedPoints.erase(m_bleedPoints.begin());
    }
    m_bleedPoints.push_back({localPos, intensity, 0.0f});
}

void BodyPart::updateBleedPoints(float dt) {
    for (auto& bp : m_bleedPoints) {
        bp.timer += dt;
        bp.intensity *= 0.998f; // Slowly fade
    }

    // Remove faded bleed points
    m_bleedPoints.erase(
        std::remove_if(m_bleedPoints.begin(), m_bleedPoints.end(),
            [](const BleedPoint& bp) { return bp.intensity < 0.01f; }),
        m_bleedPoints.end()
    );
}

void BodyPart::addWoundMark(Vec2 localPos, float size, float rotation, DamageType type) {
    if (m_woundMarks.size() >= 16) return;
    m_woundMarks.push_back({localPos, size, rotation, type});
}

} // namespace sim
