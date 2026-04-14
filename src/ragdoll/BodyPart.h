#pragma once

#include "BodyPartType.h"
#include "damage/DamageType.h"
#include "core/Types.h"
#include "math/Vec2.h"
#include <box2d/box2d.h>

namespace sim {

// Describes the shape and physical properties of a body part
struct BodyPartDef {
    BodyPartType type;
    float width;        // meters
    float height;       // meters
    float mass;         // kg
    float friction;
    float restitution;
    bool isCircle;      // Head uses circle shape
    ColorRGBA color;
    ColorRGBA outlineColor;
};

class BodyPart {
public:
    BodyPart();
    ~BodyPart();

    void init(BodyPartType type, b2Body* body, float width, float height, bool isCircle);

    BodyPartType getType() const { return m_type; }
    b2Body* getBody() const { return m_body; }

    Vec2 getPosition() const;
    float getAngle() const;
    Vec2 getWorldCenter() const;
    Vec2 getLinearVelocity() const;
    float getAngularVelocity() const;

    float getWidth() const { return m_width; }
    float getHeight() const { return m_height; }
    bool isCircle() const { return m_isCircle; }

    // Damage state visuals
    float getBruiseLevel() const { return m_bruiseLevel; }
    void setBruiseLevel(float level) { m_bruiseLevel = level; }

    float getCutLevel() const { return m_cutLevel; }
    void setCutLevel(float level) { m_cutLevel = level; }

    bool isFractured() const { return m_fractured; }
    void setFractured(bool fractured) { m_fractured = fractured; }

    float getSwelling() const { return m_swelling; }
    void setSwelling(float swelling) { m_swelling = swelling; }

    // Blood drip points
    struct BleedPoint {
        Vec2 localPos;
        float intensity;
        float timer;
    };

    void addBleedPoint(Vec2 localPos, float intensity);
    const std::vector<BleedPoint>& getBleedPoints() const { return m_bleedPoints; }
    void updateBleedPoints(float dt);

    // Visual wound marks
    struct WoundMark {
        Vec2 localPos;
        float size;
        float rotation;
        DamageType type;
    };

    void addWoundMark(Vec2 localPos, float size, float rotation, DamageType type);
    const std::vector<WoundMark>& getWoundMarks() const { return m_woundMarks; }

    // Tag for identification in physics callbacks
    static constexpr uint32_t BODY_PART_TAG = 0xB0D7;
    struct UserData {
        uint32_t tag = BODY_PART_TAG;
        BodyPartType partType;
        BodyPart* part;
    };

    UserData* getUserData() { return &m_userData; }

private:
    BodyPartType m_type;
    b2Body* m_body = nullptr;
    float m_width = 0.0f;
    float m_height = 0.0f;
    bool m_isCircle = false;

    // Visual damage state
    float m_bruiseLevel = 0.0f;   // 0-1
    float m_cutLevel = 0.0f;      // 0-1
    bool m_fractured = false;
    float m_swelling = 0.0f;      // 0-1

    std::vector<BleedPoint> m_bleedPoints;
    std::vector<WoundMark> m_woundMarks;

    UserData m_userData;
};

} // namespace sim
