#include "AnatomyConfig.h"

namespace sim {

const AnatomyConfig& AnatomyConfig::defaultConfig() {
    static AnatomyConfig config;
    return config;
}

AnatomyConfig::AnatomyConfig() {
    initBodyParts();
    initJoints();
}

void AnatomyConfig::initBodyParts() {
    // Head - circle
    m_bodyParts[static_cast<int>(BodyPartType::Head)] = {
        BodyPartType::Head,
        HEAD_RADIUS * 2, HEAD_RADIUS * 2,
        HEAD_MASS_RATIO, 0.4f, 0.2f, true,
        0.0f, 0.0f
    };

    // Neck
    m_bodyParts[static_cast<int>(BodyPartType::Neck)] = {
        BodyPartType::Neck,
        NECK_WIDTH, NECK_HEIGHT,
        0.02f, 0.3f, 0.1f, false,
        0.0f, 0.0f
    };

    // Upper Torso
    m_bodyParts[static_cast<int>(BodyPartType::UpperTorso)] = {
        BodyPartType::UpperTorso,
        UPPER_TORSO_WIDTH, UPPER_TORSO_HEIGHT,
        UPPER_TORSO_MASS_RATIO, 0.4f, 0.15f, false,
        0.0f, 0.0f
    };

    // Lower Torso
    m_bodyParts[static_cast<int>(BodyPartType::LowerTorso)] = {
        BodyPartType::LowerTorso,
        LOWER_TORSO_WIDTH, LOWER_TORSO_HEIGHT,
        LOWER_TORSO_MASS_RATIO, 0.4f, 0.15f, false,
        0.0f, 0.0f
    };

    // Upper Arms
    m_bodyParts[static_cast<int>(BodyPartType::UpperArmLeft)] = {
        BodyPartType::UpperArmLeft,
        UPPER_ARM_WIDTH, UPPER_ARM_HEIGHT,
        UPPER_ARM_MASS_RATIO, 0.3f, 0.1f, false,
        0.0f, 0.0f
    };

    m_bodyParts[static_cast<int>(BodyPartType::UpperArmRight)] = {
        BodyPartType::UpperArmRight,
        UPPER_ARM_WIDTH, UPPER_ARM_HEIGHT,
        UPPER_ARM_MASS_RATIO, 0.3f, 0.1f, false,
        0.0f, 0.0f
    };

    // Lower Arms
    m_bodyParts[static_cast<int>(BodyPartType::LowerArmLeft)] = {
        BodyPartType::LowerArmLeft,
        LOWER_ARM_WIDTH, LOWER_ARM_HEIGHT,
        LOWER_ARM_MASS_RATIO, 0.3f, 0.1f, false,
        0.0f, 0.0f
    };

    m_bodyParts[static_cast<int>(BodyPartType::LowerArmRight)] = {
        BodyPartType::LowerArmRight,
        LOWER_ARM_WIDTH, LOWER_ARM_HEIGHT,
        LOWER_ARM_MASS_RATIO, 0.3f, 0.1f, false,
        0.0f, 0.0f
    };

    // Hands
    m_bodyParts[static_cast<int>(BodyPartType::HandLeft)] = {
        BodyPartType::HandLeft,
        HAND_WIDTH, HAND_HEIGHT,
        HAND_MASS_RATIO, 0.3f, 0.1f, false,
        0.0f, 0.0f
    };

    m_bodyParts[static_cast<int>(BodyPartType::HandRight)] = {
        BodyPartType::HandRight,
        HAND_WIDTH, HAND_HEIGHT,
        HAND_MASS_RATIO, 0.3f, 0.1f, false,
        0.0f, 0.0f
    };

    // Upper Legs
    m_bodyParts[static_cast<int>(BodyPartType::UpperLegLeft)] = {
        BodyPartType::UpperLegLeft,
        UPPER_LEG_WIDTH, UPPER_LEG_HEIGHT,
        UPPER_LEG_MASS_RATIO, 0.4f, 0.15f, false,
        0.0f, 0.0f
    };

    m_bodyParts[static_cast<int>(BodyPartType::UpperLegRight)] = {
        BodyPartType::UpperLegRight,
        UPPER_LEG_WIDTH, UPPER_LEG_HEIGHT,
        UPPER_LEG_MASS_RATIO, 0.4f, 0.15f, false,
        0.0f, 0.0f
    };

    // Lower Legs
    m_bodyParts[static_cast<int>(BodyPartType::LowerLegLeft)] = {
        BodyPartType::LowerLegLeft,
        LOWER_LEG_WIDTH, LOWER_LEG_HEIGHT,
        LOWER_LEG_MASS_RATIO, 0.4f, 0.15f, false,
        0.0f, 0.0f
    };

    m_bodyParts[static_cast<int>(BodyPartType::LowerLegRight)] = {
        BodyPartType::LowerLegRight,
        LOWER_LEG_WIDTH, LOWER_LEG_HEIGHT,
        LOWER_LEG_MASS_RATIO, 0.4f, 0.15f, false,
        0.0f, 0.0f
    };

    // Feet
    m_bodyParts[static_cast<int>(BodyPartType::FootLeft)] = {
        BodyPartType::FootLeft,
        FOOT_WIDTH, FOOT_HEIGHT,
        FOOT_MASS_RATIO, 0.5f, 0.2f, false,
        0.0f, 0.0f
    };

    m_bodyParts[static_cast<int>(BodyPartType::FootRight)] = {
        BodyPartType::FootRight,
        FOOT_WIDTH, FOOT_HEIGHT,
        FOOT_MASS_RATIO, 0.5f, 0.2f, false,
        0.0f, 0.0f
    };
}

void AnatomyConfig::initJoints() {
    m_joints.reserve(15);

    // Head to Neck
    m_joints.push_back({
        BodyPartType::Neck, BodyPartType::Head,
        0.0f, -NECK_HEIGHT / 2,
        0.0f, HEAD_RADIUS * 0.7f,
        -NECK_ANGLE_LIMIT, NECK_ANGLE_LIMIT,
        5.0f, true, 120.0f
    });

    // Neck to Upper Torso
    m_joints.push_back({
        BodyPartType::UpperTorso, BodyPartType::Neck,
        0.0f, -UPPER_TORSO_HEIGHT / 2,
        0.0f, NECK_HEIGHT / 2,
        -0.3f, 0.3f,
        8.0f, true, 150.0f
    });

    // Upper Torso to Lower Torso (spine)
    m_joints.push_back({
        BodyPartType::UpperTorso, BodyPartType::LowerTorso,
        0.0f, UPPER_TORSO_HEIGHT / 2,
        0.0f, -LOWER_TORSO_HEIGHT / 2,
        -SPINE_ANGLE_LIMIT, SPINE_ANGLE_LIMIT,
        10.0f, false, 300.0f
    });

    // Left Shoulder
    m_joints.push_back({
        BodyPartType::UpperTorso, BodyPartType::UpperArmLeft,
        -UPPER_TORSO_WIDTH / 2, -UPPER_TORSO_HEIGHT / 2 + 0.04f,
        0.0f, -UPPER_ARM_HEIGHT / 2,
        SHOULDER_ANGLE_MIN, SHOULDER_ANGLE_MAX,
        3.0f, true, 100.0f
    });

    // Right Shoulder
    m_joints.push_back({
        BodyPartType::UpperTorso, BodyPartType::UpperArmRight,
        UPPER_TORSO_WIDTH / 2, -UPPER_TORSO_HEIGHT / 2 + 0.04f,
        0.0f, -UPPER_ARM_HEIGHT / 2,
        -SHOULDER_ANGLE_MAX, -SHOULDER_ANGLE_MIN,
        3.0f, true, 100.0f
    });

    // Left Elbow
    m_joints.push_back({
        BodyPartType::UpperArmLeft, BodyPartType::LowerArmLeft,
        0.0f, UPPER_ARM_HEIGHT / 2,
        0.0f, -LOWER_ARM_HEIGHT / 2,
        ELBOW_ANGLE_MIN, ELBOW_ANGLE_MAX,
        2.0f, true, 80.0f
    });

    // Right Elbow
    m_joints.push_back({
        BodyPartType::UpperArmRight, BodyPartType::LowerArmRight,
        0.0f, UPPER_ARM_HEIGHT / 2,
        0.0f, -LOWER_ARM_HEIGHT / 2,
        -ELBOW_ANGLE_MAX, -ELBOW_ANGLE_MIN,
        2.0f, true, 80.0f
    });

    // Left Wrist
    m_joints.push_back({
        BodyPartType::LowerArmLeft, BodyPartType::HandLeft,
        0.0f, LOWER_ARM_HEIGHT / 2,
        0.0f, -HAND_HEIGHT / 2,
        -WRIST_ANGLE_LIMIT, WRIST_ANGLE_LIMIT,
        1.0f, true, 50.0f
    });

    // Right Wrist
    m_joints.push_back({
        BodyPartType::LowerArmRight, BodyPartType::HandRight,
        0.0f, LOWER_ARM_HEIGHT / 2,
        0.0f, -HAND_HEIGHT / 2,
        -WRIST_ANGLE_LIMIT, WRIST_ANGLE_LIMIT,
        1.0f, true, 50.0f
    });

    // Left Hip
    m_joints.push_back({
        BodyPartType::LowerTorso, BodyPartType::UpperLegLeft,
        -LOWER_TORSO_WIDTH / 4, LOWER_TORSO_HEIGHT / 2,
        0.0f, -UPPER_LEG_HEIGHT / 2,
        HIP_ANGLE_MIN, HIP_ANGLE_MAX,
        5.0f, true, 200.0f
    });

    // Right Hip
    m_joints.push_back({
        BodyPartType::LowerTorso, BodyPartType::UpperLegRight,
        LOWER_TORSO_WIDTH / 4, LOWER_TORSO_HEIGHT / 2,
        0.0f, -UPPER_LEG_HEIGHT / 2,
        -HIP_ANGLE_MAX, -HIP_ANGLE_MIN,
        5.0f, true, 200.0f
    });

    // Left Knee
    m_joints.push_back({
        BodyPartType::UpperLegLeft, BodyPartType::LowerLegLeft,
        0.0f, UPPER_LEG_HEIGHT / 2,
        0.0f, -LOWER_LEG_HEIGHT / 2,
        -KNEE_ANGLE_MAX, -KNEE_ANGLE_MIN,
        4.0f, true, 120.0f
    });

    // Right Knee
    m_joints.push_back({
        BodyPartType::UpperLegRight, BodyPartType::LowerLegRight,
        0.0f, UPPER_LEG_HEIGHT / 2,
        0.0f, -LOWER_LEG_HEIGHT / 2,
        KNEE_ANGLE_MIN, KNEE_ANGLE_MAX,
        4.0f, true, 120.0f
    });

    // Left Ankle
    m_joints.push_back({
        BodyPartType::LowerLegLeft, BodyPartType::FootLeft,
        0.0f, LOWER_LEG_HEIGHT / 2,
        -FOOT_WIDTH / 4, -FOOT_HEIGHT / 2,
        -ANKLE_ANGLE_LIMIT, ANKLE_ANGLE_LIMIT,
        2.0f, true, 60.0f
    });

    // Right Ankle
    m_joints.push_back({
        BodyPartType::LowerLegRight, BodyPartType::FootRight,
        0.0f, LOWER_LEG_HEIGHT / 2,
        FOOT_WIDTH / 4, -FOOT_HEIGHT / 2,
        -ANKLE_ANGLE_LIMIT, ANKLE_ANGLE_LIMIT,
        2.0f, true, 60.0f
    });
}

} // namespace sim
