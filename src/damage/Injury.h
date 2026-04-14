#pragma once

#include "DamageType.h"
#include "ragdoll/BodyPartType.h"
#include "math/Vec2.h"

namespace sim {

struct Injury {
    DamageType type = DamageType::None;
    SeverityLevel severity = SeverityLevel::None;
    BodyPartType bodyPart = BodyPartType::Head;
    float damage = 0.0f;
    float bleedRate = 0.0f;
    float timeCreated = 0.0f;
    Vec2 position;     // World position where injury occurred
    Vec2 localPos;     // Local position on body part
    bool isBleeding = false;
    bool isOpen = false; // Open wound (cut, laceration, compound fracture)

    float getBleedAmount(float dt) const {
        if (!isBleeding) return 0.0f;
        return bleedRate * dt;
    }

    const char* getDescription() const;
};

} // namespace sim
