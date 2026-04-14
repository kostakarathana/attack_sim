#pragma once
#include "BodyDiagram.h"
#include "TextRenderer.h"
#include "ai/BehaviorState.h"
#include <SDL2/SDL.h>
#include <vector>
#include <string>

namespace sim {

class DamageSystem;
class Ragdoll;
class BehaviorSystem;

class DamagePanel {
public:
    DamagePanel() = default;

    void init(int screenWidth);
    void update(const DamageSystem& damageSystem, const Ragdoll& ragdoll, float dt,
                const BehaviorSystem* behavior = nullptr);
    void render(SDL_Renderer* renderer, TextRenderer& textRenderer);

private:
    void renderBackground(SDL_Renderer* renderer);
    void renderTitle(SDL_Renderer* renderer, TextRenderer& textRenderer);
    void renderOverallStatus(SDL_Renderer* renderer, TextRenderer& textRenderer);
    void renderBodyDiagram(SDL_Renderer* renderer, TextRenderer& textRenderer);
    void renderInjuryLog(SDL_Renderer* renderer, TextRenderer& textRenderer);
    void renderVitals(SDL_Renderer* renderer, TextRenderer& textRenderer);
    void renderEmotionalState(SDL_Renderer* renderer, TextRenderer& textRenderer);

    struct InjuryLogEntry {
        std::string text;
        float time;
        float fadeTimer;
    };

    int m_panelX = 0;
    int m_panelY = 10;
    int m_panelWidth = 280;
    int m_panelHeight = 620;

    float m_overallHealth = 100.0f;
    float m_consciousness = 100.0f;
    float m_bloodLevel = 100.0f;
    bool m_isAlive = true;

    std::vector<InjuryLogEntry> m_injuryLog;
    static constexpr int MAX_LOG_ENTRIES = 8;
    static constexpr float LOG_FADE_TIME = 10.0f;

    BodyDiagram m_bodyDiagram;
    const DamageSystem* m_damageSystem = nullptr;

    // Emotional state info
    EmotionalState m_emotionalState = EmotionalState::Calm;
    float m_fearLevel = 0.0f;
    float m_painLevel = 0.0f;
    float m_adrenaline = 0.0f;
};

} // namespace sim
