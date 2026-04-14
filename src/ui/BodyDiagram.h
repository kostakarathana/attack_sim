#pragma once
#include "ragdoll/BodyPartType.h"
#include "core/Types.h"
#include <SDL2/SDL.h>
#include <unordered_map>

namespace sim {

class DamageSystem;
class TextRenderer;

class BodyDiagram {
public:
    BodyDiagram() = default;

    void render(SDL_Renderer* renderer, const DamageSystem& damageSystem,
                TextRenderer& textRenderer, int x, int y, float scale = 1.0f);

private:
    struct PartVisual {
        int offsetX, offsetY;
        int width, height;
        bool isCircle;
    };

    void initPartVisuals();
    ColorRGBA getHealthColor(float healthPercent) const;
    void renderBodyPart(SDL_Renderer* renderer, const PartVisual& visual,
                        float healthPercent, int baseX, int baseY, float scale);

    std::unordered_map<BodyPartType, PartVisual> m_partVisuals;
    bool m_initialized = false;
};

} // namespace sim
