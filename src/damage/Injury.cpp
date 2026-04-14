#include "Injury.h"
#include <cstdio>

namespace sim {

const char* Injury::getDescription() const {
    static char buffer[128];
    std::snprintf(buffer, sizeof(buffer), "%s %s on %s",
                  severityName(severity),
                  damageTypeName(type),
                  bodyPartName(bodyPart));
    return buffer;
}

} // namespace sim
