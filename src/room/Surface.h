#pragma once
#include "math/Vec2.h"
#include <box2d/box2d.h>

namespace sim {

class Surface {
public:
    enum class Type {
        Floor,
        LeftWall,
        RightWall,
        Ceiling
    };

    Surface() = default;
    Surface(Type type, b2Body* body, float friction, float restitution);

    Type getType() const { return m_type; }
    b2Body* getBody() const { return m_body; }
    float getFriction() const { return m_friction; }
    float getRestitution() const { return m_restitution; }

    bool isFloor() const { return m_type == Type::Floor; }
    bool isWall() const { return m_type == Type::LeftWall || m_type == Type::RightWall; }

private:
    Type m_type = Type::Floor;
    b2Body* m_body = nullptr;
    float m_friction = 0.6f;
    float m_restitution = 0.2f;
};

} // namespace sim
