#include "RagdollFactory.h"
#include "physics/PhysicsConversions.h"
#include "core/Constants.h"

namespace sim {

std::unique_ptr<Ragdoll> RagdollFactory::create(PhysicsWorld& physics,
                                                  float centerX, float centerY,
                                                  const AnatomyConfig& config) {
    auto ragdoll = std::make_unique<Ragdoll>();

    createBodyParts(*ragdoll, physics, centerX, centerY, config);
    createJoints(*ragdoll, physics, config);

    return ragdoll;
}

RagdollFactory::BodyPartPosition RagdollFactory::calculatePartPosition(
    BodyPartType type, float centerX, float centerY, const AnatomyConfig& config) {

    // Center is at the middle of the upper torso
    // All positions calculated relative to that
    float x = centerX;
    float y = centerY;

    switch (type) {
        case BodyPartType::UpperTorso:
            break;

        case BodyPartType::Neck:
            y = centerY - UPPER_TORSO_HEIGHT / 2 - NECK_HEIGHT / 2;
            break;

        case BodyPartType::Head:
            y = centerY - UPPER_TORSO_HEIGHT / 2 - NECK_HEIGHT - HEAD_RADIUS;
            break;

        case BodyPartType::LowerTorso:
            y = centerY + UPPER_TORSO_HEIGHT / 2 + LOWER_TORSO_HEIGHT / 2;
            break;

        case BodyPartType::UpperArmLeft:
            x = centerX - UPPER_TORSO_WIDTH / 2 - UPPER_ARM_WIDTH / 2;
            y = centerY - UPPER_TORSO_HEIGHT / 2 + 0.04f + UPPER_ARM_HEIGHT / 2;
            break;

        case BodyPartType::UpperArmRight:
            x = centerX + UPPER_TORSO_WIDTH / 2 + UPPER_ARM_WIDTH / 2;
            y = centerY - UPPER_TORSO_HEIGHT / 2 + 0.04f + UPPER_ARM_HEIGHT / 2;
            break;

        case BodyPartType::LowerArmLeft:
            x = centerX - UPPER_TORSO_WIDTH / 2 - UPPER_ARM_WIDTH / 2;
            y = centerY - UPPER_TORSO_HEIGHT / 2 + 0.04f + UPPER_ARM_HEIGHT + LOWER_ARM_HEIGHT / 2;
            break;

        case BodyPartType::LowerArmRight:
            x = centerX + UPPER_TORSO_WIDTH / 2 + UPPER_ARM_WIDTH / 2;
            y = centerY - UPPER_TORSO_HEIGHT / 2 + 0.04f + UPPER_ARM_HEIGHT + LOWER_ARM_HEIGHT / 2;
            break;

        case BodyPartType::HandLeft:
            x = centerX - UPPER_TORSO_WIDTH / 2 - UPPER_ARM_WIDTH / 2;
            y = centerY - UPPER_TORSO_HEIGHT / 2 + 0.04f + UPPER_ARM_HEIGHT + LOWER_ARM_HEIGHT + HAND_HEIGHT / 2;
            break;

        case BodyPartType::HandRight:
            x = centerX + UPPER_TORSO_WIDTH / 2 + UPPER_ARM_WIDTH / 2;
            y = centerY - UPPER_TORSO_HEIGHT / 2 + 0.04f + UPPER_ARM_HEIGHT + LOWER_ARM_HEIGHT + HAND_HEIGHT / 2;
            break;

        case BodyPartType::UpperLegLeft:
            x = centerX - LOWER_TORSO_WIDTH / 4;
            y = centerY + UPPER_TORSO_HEIGHT / 2 + LOWER_TORSO_HEIGHT + UPPER_LEG_HEIGHT / 2;
            break;

        case BodyPartType::UpperLegRight:
            x = centerX + LOWER_TORSO_WIDTH / 4;
            y = centerY + UPPER_TORSO_HEIGHT / 2 + LOWER_TORSO_HEIGHT + UPPER_LEG_HEIGHT / 2;
            break;

        case BodyPartType::LowerLegLeft:
            x = centerX - LOWER_TORSO_WIDTH / 4;
            y = centerY + UPPER_TORSO_HEIGHT / 2 + LOWER_TORSO_HEIGHT + UPPER_LEG_HEIGHT + LOWER_LEG_HEIGHT / 2;
            break;

        case BodyPartType::LowerLegRight:
            x = centerX + LOWER_TORSO_WIDTH / 4;
            y = centerY + UPPER_TORSO_HEIGHT / 2 + LOWER_TORSO_HEIGHT + UPPER_LEG_HEIGHT + LOWER_LEG_HEIGHT / 2;
            break;

        case BodyPartType::FootLeft:
            x = centerX - LOWER_TORSO_WIDTH / 4 + FOOT_WIDTH / 4;
            y = centerY + UPPER_TORSO_HEIGHT / 2 + LOWER_TORSO_HEIGHT + UPPER_LEG_HEIGHT + LOWER_LEG_HEIGHT + FOOT_HEIGHT / 2;
            break;

        case BodyPartType::FootRight:
            x = centerX + LOWER_TORSO_WIDTH / 4 + FOOT_WIDTH / 4;
            y = centerY + UPPER_TORSO_HEIGHT / 2 + LOWER_TORSO_HEIGHT + UPPER_LEG_HEIGHT + LOWER_LEG_HEIGHT + FOOT_HEIGHT / 2;
            break;

        default:
            break;
    }

    return {x, y, 0.0f};
}

void RagdollFactory::createBodyParts(Ragdoll& ragdoll, PhysicsWorld& physics,
                                      float centerX, float centerY,
                                      const AnatomyConfig& config) {
    // Collision categories
    constexpr uint16_t RAGDOLL_CATEGORY = 0x0002;
    constexpr uint16_t WALL_CATEGORY = 0x0001;
    constexpr uint16_t RAGDOLL_MASK = WALL_CATEGORY; // Ragdoll collides with walls, not self

    for (int i = 0; i < BODY_PART_COUNT; ++i) {
        BodyPartType type = static_cast<BodyPartType>(i);
        const auto& partConfig = config.getBodyPartConfig(type);
        auto pos = calculatePartPosition(type, centerX, centerY, config);

        b2Body* body = physics.createDynamicBody(pos.x, pos.y, pos.angle);

        // Set mass properties
        float density = (TOTAL_MASS * partConfig.massRatio) /
                        (partConfig.width * partConfig.height);

        BodyPart* part = ragdoll.getBodyPart(type);
        part->init(type, body, partConfig.width, partConfig.height, partConfig.isCircle);

        if (partConfig.isCircle) {
            physics.addCircleFixture(body, partConfig.width / 2,
                                     density, partConfig.friction, partConfig.restitution,
                                     RAGDOLL_CATEGORY, RAGDOLL_MASK | RAGDOLL_CATEGORY,
                                     part->getUserData());
        } else {
            physics.addBoxFixture(body, partConfig.width / 2, partConfig.height / 2,
                                  density, partConfig.friction, partConfig.restitution,
                                  RAGDOLL_CATEGORY, RAGDOLL_MASK | RAGDOLL_CATEGORY,
                                  part->getUserData());
        }

        // Lighter parts have more damping
        body->SetLinearDamping(0.1f + (1.0f - partConfig.massRatio) * 0.3f);
        body->SetAngularDamping(0.5f);
    }
}

void RagdollFactory::createJoints(Ragdoll& ragdoll, PhysicsWorld& physics,
                                   const AnatomyConfig& config) {
    auto& joints = const_cast<std::vector<RagdollJoint>&>(ragdoll.getJoints());

    for (const auto& jointConfig : config.getJoints()) {
        BodyPart* parentPart = ragdoll.getBodyPart(jointConfig.parent);
        BodyPart* childPart = ragdoll.getBodyPart(jointConfig.child);

        if (!parentPart || !childPart) continue;

        b2Body* parentBody = parentPart->getBody();
        b2Body* childBody = childPart->getBody();

        if (!parentBody || !childBody) continue;

        // Calculate world anchor point
        b2Vec2 parentPos = parentBody->GetPosition();
        b2Vec2 anchor(
            parentPos.x + jointConfig.anchorParentX,
            parentPos.y + jointConfig.anchorParentY
        );

        b2RevoluteJoint* joint = physics.createRevoluteJoint(
            parentBody, childBody, anchor,
            jointConfig.lowerAngle, jointConfig.upperAngle,
            true,
            0.0f, jointConfig.motorTorque
        );

        RagdollJoint rj;
        rj.joint = joint;
        rj.partA = jointConfig.parent;
        rj.partB = jointConfig.child;
        rj.breakable = jointConfig.breakable;
        rj.breakForce = jointConfig.breakForce;

        joints.push_back(rj);
    }
}

} // namespace sim
