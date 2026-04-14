#pragma once

#include "ragdoll/BodyPartType.h"
#include "core/Constants.h"
#include "core/Types.h"
#include <array>

namespace sim {

struct BodyPartConfig {
    BodyPartType type;
    float width;
    float height;
    float massRatio;
    float friction;
    float restitution;
    bool isCircle;
    float offsetX; // Offset from parent anchor (meters)
    float offsetY;
};

struct JointConfig {
    BodyPartType parent;
    BodyPartType child;
    float anchorParentX; // Relative to parent center
    float anchorParentY;
    float anchorChildX;  // Relative to child center
    float anchorChildY;
    float lowerAngle;
    float upperAngle;
    float motorTorque;
    bool breakable;
    float breakForce;
};

class AnatomyConfig {
public:
    static const AnatomyConfig& defaultConfig();

    const std::array<BodyPartConfig, BODY_PART_COUNT>& getBodyParts() const { return m_bodyParts; }
    const std::vector<JointConfig>& getJoints() const { return m_joints; }

    const BodyPartConfig& getBodyPartConfig(BodyPartType type) const {
        return m_bodyParts[static_cast<int>(type)];
    }

private:
    AnatomyConfig();

    void initBodyParts();
    void initJoints();

    std::array<BodyPartConfig, BODY_PART_COUNT> m_bodyParts;
    std::vector<JointConfig> m_joints;
};

} // namespace sim
