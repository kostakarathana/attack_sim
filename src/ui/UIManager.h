#pragma once
#include "DamagePanel.h"
#include "TextRenderer.h"
#include <SDL2/SDL.h>

namespace sim {

class DamageSystem;
class Ragdoll;
class BehaviorSystem;

class UIManager {
public:
    UIManager() = default;
    ~UIManager() = default;

    bool init(SDL_Renderer* renderer, int screenWidth);
    void shutdown();
    void update(const DamageSystem& damageSystem, const Ragdoll& ragdoll, float dt,
                const BehaviorSystem* behavior = nullptr);
    void render(SDL_Renderer* renderer);

private:
    TextRenderer m_textRenderer;
    DamagePanel m_damagePanel;
    bool m_initialized = false;
};

} // namespace sim
