#include "Surface.h"

namespace sim {

Surface::Surface(Type type, b2Body* body, float friction, float restitution)
    : m_type(type), m_body(body), m_friction(friction), m_restitution(restitution) {
}

} // namespace sim
