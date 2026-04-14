#include "UIManager.h"
#include "damage/DamageSystem.h"
#include "ragdoll/Ragdoll.h"

namespace sim {

bool UIManager::init(SDL_Renderer* renderer, int screenWidth) {
    if (!m_textRenderer.init(renderer)) {
        return false;
    }
    m_damagePanel.init(screenWidth);
    m_initialized = true;
    return true;
}

void UIManager::shutdown() {
    m_textRenderer.shutdown();
    m_initialized = false;
}

void UIManager::update(const DamageSystem& damageSystem, const Ragdoll& ragdoll, float dt,
                        const BehaviorSystem* behavior) {
    if (!m_initialized) return;
    m_damagePanel.update(damageSystem, ragdoll, dt, behavior);
}

void UIManager::render(SDL_Renderer* renderer) {
    if (!m_initialized) return;
    m_damagePanel.render(renderer, m_textRenderer);
}

} // namespace sim
