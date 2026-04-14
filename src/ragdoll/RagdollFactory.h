#pragma once

#include "Ragdoll.h"
#include "AnatomyConfig.h"
#include "physics/PhysicsWorld.h"
#include <memory>

namespace sim {

// Factory class to construct a ragdoll with proper anatomy
class RagdollFactory {
public:
    static std::unique_ptr<Ragdoll> create(PhysicsWorld& physics,
                                            float centerX, float centerY,
                                            const AnatomyConfig& config = AnatomyConfig::defaultConfig());

private:
    static void createBodyParts(Ragdoll& ragdoll, PhysicsWorld& physics,
                                 float centerX, float centerY,
                                 const AnatomyConfig& config);

    static void createJoints(Ragdoll& ragdoll, PhysicsWorld& physics,
                              const AnatomyConfig& config);

    // Calculate world position for each body part based on anatomy
    struct BodyPartPosition {
        float x, y, angle;
    };
    static BodyPartPosition calculatePartPosition(BodyPartType type,
                                                    float centerX, float centerY,
                                                    const AnatomyConfig& config);
};

} // namespace sim
