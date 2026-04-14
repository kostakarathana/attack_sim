#include "BodyDiagram.h"
#include "TextRenderer.h"
#include "damage/DamageSystem.h"
#include <SDL2/SDL2_gfxPrimitives.h>
#include <cmath>

namespace sim {

void BodyDiagram::initPartVisuals() {
    if (m_initialized) return;
    m_initialized = true;

    // Layout of body diagram (relative to center, in pixels)
    // Head
    m_partVisuals[BodyPartType::Head] = {0, -70, 24, 28, true};
    // Neck
    m_partVisuals[BodyPartType::Neck] = {0, -52, 8, 10, false};

    // Torso
    m_partVisuals[BodyPartType::UpperTorso] = {0, -38, 36, 22, false};
    m_partVisuals[BodyPartType::LowerTorso] = {0, -16, 32, 20, false};

    // Left arm
    m_partVisuals[BodyPartType::UpperArmLeft] = {-28, -38, 10, 22, false};
    m_partVisuals[BodyPartType::LowerArmLeft] = {-32, -14, 8, 22, false};
    m_partVisuals[BodyPartType::HandLeft] = {-34, 8, 8, 8, false};

    // Right arm
    m_partVisuals[BodyPartType::UpperArmRight] = {28, -38, 10, 22, false};
    m_partVisuals[BodyPartType::LowerArmRight] = {32, -14, 8, 22, false};
    m_partVisuals[BodyPartType::HandRight] = {34, 8, 8, 8, false};

    // Left leg
    m_partVisuals[BodyPartType::UpperLegLeft] = {-12, 8, 12, 28, false};
    m_partVisuals[BodyPartType::LowerLegLeft] = {-12, 38, 10, 28, false};
    m_partVisuals[BodyPartType::FootLeft] = {-12, 66, 14, 6, false};

    // Right leg
    m_partVisuals[BodyPartType::UpperLegRight] = {12, 8, 12, 28, false};
    m_partVisuals[BodyPartType::LowerLegRight] = {12, 38, 10, 28, false};
    m_partVisuals[BodyPartType::FootRight] = {14, 66, 14, 6, false};
}

ColorRGBA BodyDiagram::getHealthColor(float healthPercent) const {
    if (healthPercent > 0.75f) {
        return Colors::HealthGreen;
    } else if (healthPercent > 0.50f) {
        return Colors::HealthYellow;
    } else if (healthPercent > 0.25f) {
        return ColorRGBA(255, 140, 0, 255); // orange
    } else if (healthPercent > 0.0f) {
        return Colors::HealthRed;
    } else {
        return ColorRGBA(80, 0, 0, 255); // very dark red - destroyed
    }
}

void BodyDiagram::renderBodyPart(SDL_Renderer* renderer, const PartVisual& visual,
                                  float healthPercent, int baseX, int baseY, float scale) {
    int x = baseX + static_cast<int>(visual.offsetX * scale);
    int y = baseY + static_cast<int>(visual.offsetY * scale);
    int w = static_cast<int>(visual.width * scale);
    int h = static_cast<int>(visual.height * scale);

    ColorRGBA color = getHealthColor(healthPercent);

    if (visual.isCircle) {
        int r = w / 2;
        filledEllipseRGBA(renderer, x, y, r, static_cast<int>(h / 2),
                          color.r, color.g, color.b, 200);
        aaellipseRGBA(renderer, x, y, r, static_cast<int>(h / 2),
                      40, 40, 40, 200);
    } else {
        int hw = w / 2, hh = h / 2;
        boxRGBA(renderer, x - hw, y - hh, x + hw, y + hh,
                color.r, color.g, color.b, 200);
        rectangleRGBA(renderer, x - hw, y - hh, x + hw, y + hh,
                      40, 40, 40, 200);
    }
}

void BodyDiagram::render(SDL_Renderer* renderer, const DamageSystem& damageSystem,
                          TextRenderer& textRenderer, int x, int y, float scale) {
    initPartVisuals();

    for (int i = 0; i < static_cast<int>(BodyPartType::COUNT); ++i) {
        BodyPartType type = static_cast<BodyPartType>(i);
        auto it = m_partVisuals.find(type);
        if (it == m_partVisuals.end()) continue;

        float healthPct = damageSystem.getBodyPartHealthPercent(type);
        renderBodyPart(renderer, it->second, healthPct, x, y, scale);
    }
}

} // namespace sim
