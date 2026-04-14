#include "DamagePanel.h"
#include "damage/DamageSystem.h"
#include "ragdoll/Ragdoll.h"
#include "ai/BehaviorSystem.h"
#include "core/Constants.h"
#include <SDL2/SDL2_gfxPrimitives.h>
#include <sstream>
#include <iomanip>
#include <algorithm>

namespace sim {

void DamagePanel::init(int screenWidth) {
    m_panelX = screenWidth - m_panelWidth - 10;
}

void DamagePanel::update(const DamageSystem& damageSystem, const Ragdoll& ragdoll, float dt,
                          const BehaviorSystem* behavior) {
    m_damageSystem = &damageSystem;
    m_overallHealth = damageSystem.getOverallHealth();
    m_consciousness = damageSystem.getConsciousness();
    m_bloodLevel = damageSystem.getBloodLevel();
    m_isAlive = damageSystem.isAlive();

    // Get emotional state from behavior system
    if (behavior) {
        m_emotionalState = behavior->getEmotionalState();
        m_fearLevel = behavior->getFearLevel();
        m_painLevel = behavior->getPainLevel();
        m_adrenaline = behavior->getAdrenaline();
    }

    // Update injury log entries
    const auto& recentInjuries = damageSystem.getRecentInjuries();
    for (const auto& injury : recentInjuries) {
        InjuryLogEntry entry;
        entry.text = injury.getDescription();
        entry.time = 0.0f;
        entry.fadeTimer = LOG_FADE_TIME;
        m_injuryLog.insert(m_injuryLog.begin(), entry);
    }

    // Trim log
    while (m_injuryLog.size() > MAX_LOG_ENTRIES) {
        m_injuryLog.pop_back();
    }

    // Update fade timers
    for (auto& entry : m_injuryLog) {
        entry.time += dt;
        entry.fadeTimer -= dt;
    }

    // Remove fully faded entries
    m_injuryLog.erase(
        std::remove_if(m_injuryLog.begin(), m_injuryLog.end(),
            [](const InjuryLogEntry& e) { return e.fadeTimer <= 0; }),
        m_injuryLog.end()
    );
}

void DamagePanel::render(SDL_Renderer* renderer, TextRenderer& textRenderer) {
    renderBackground(renderer);
    renderTitle(renderer, textRenderer);
    renderVitals(renderer, textRenderer);
    renderEmotionalState(renderer, textRenderer);
    renderBodyDiagram(renderer, textRenderer);
    renderInjuryLog(renderer, textRenderer);
}

void DamagePanel::renderBackground(SDL_Renderer* renderer) {
    // Panel background with transparency
    boxRGBA(renderer, m_panelX, m_panelY,
            m_panelX + m_panelWidth, m_panelY + m_panelHeight,
            20, 20, 30, 200);

    // Border
    rectangleRGBA(renderer, m_panelX, m_panelY,
                  m_panelX + m_panelWidth, m_panelY + m_panelHeight,
                  60, 60, 80, 220);

    // Title bar
    boxRGBA(renderer, m_panelX, m_panelY,
            m_panelX + m_panelWidth, m_panelY + 28,
            40, 40, 55, 240);
    hlineRGBA(renderer, m_panelX, m_panelX + m_panelWidth, m_panelY + 28,
              60, 60, 80, 220);
}

void DamagePanel::renderTitle(SDL_Renderer* renderer, TextRenderer& textRenderer) {
    SDL_Color titleColor = {220, 220, 230, 255};
    textRenderer.renderTextCentered("DAMAGE REPORT",
        m_panelX + m_panelWidth / 2, m_panelY + 14,
        titleColor, 13);
}

void DamagePanel::renderVitals(SDL_Renderer* renderer, TextRenderer& textRenderer) {
    int y = m_panelY + 38;
    int barX = m_panelX + 80;
    int barWidth = m_panelWidth - 94;
    int barHeight = 12;
    int spacing = 22;

    // Status text color
    SDL_Color labelColor = {160, 160, 180, 255};
    SDL_Color valueColor = {220, 220, 230, 255};

    // Health bar
    {
        textRenderer.renderText("Health", m_panelX + 10, y - 2, labelColor, 11);

        // Background
        boxRGBA(renderer, barX, y, barX + barWidth, y + barHeight, 40, 40, 50, 200);

        // Fill
        int fillWidth = static_cast<int>(barWidth * m_overallHealth / 100.0f);
        ColorRGBA hColor;
        if (m_overallHealth > 60) hColor = Colors::HealthGreen;
        else if (m_overallHealth > 30) hColor = Colors::HealthYellow;
        else hColor = Colors::HealthRed;
        boxRGBA(renderer, barX, y, barX + fillWidth, y + barHeight,
                hColor.r, hColor.g, hColor.b, 220);

        // Percentage
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(0) << m_overallHealth << "%";
        textRenderer.renderTextCentered(oss.str(),
            barX + barWidth / 2, y + barHeight / 2, valueColor, 10);
    }
    y += spacing;

    // Consciousness bar
    {
        textRenderer.renderText("Conscious", m_panelX + 10, y - 2, labelColor, 11);
        boxRGBA(renderer, barX, y, barX + barWidth, y + barHeight, 40, 40, 50, 200);
        int fillWidth = static_cast<int>(barWidth * m_consciousness / 100.0f);
        ColorRGBA cColor = m_consciousness > 50 ? ColorRGBA(100, 180, 255, 255)
                                                 : ColorRGBA(255, 140, 0, 255);
        boxRGBA(renderer, barX, y, barX + fillWidth, y + barHeight,
                cColor.r, cColor.g, cColor.b, 220);
    }
    y += spacing;

    // Blood level
    {
        textRenderer.renderText("Blood", m_panelX + 10, y - 2, labelColor, 11);
        boxRGBA(renderer, barX, y, barX + barWidth, y + barHeight, 40, 40, 50, 200);
        int fillWidth = static_cast<int>(barWidth * m_bloodLevel / 100.0f);
        boxRGBA(renderer, barX, y, barX + fillWidth, y + barHeight,
                180, 20, 20, 220);
    }
    y += spacing;

    // Alive/Dead status
    if (!m_isAlive) {
        SDL_Color deadColor = {255, 60, 60, 255};
        textRenderer.renderTextCentered("** DECEASED **",
            m_panelX + m_panelWidth / 2, y + 4, deadColor, 14);
        y += spacing;
    }
}

void DamagePanel::renderEmotionalState(SDL_Renderer* renderer, TextRenderer& textRenderer) {
    int y = m_panelY + 128;
    int barX = m_panelX + 80;
    int barWidth = m_panelWidth - 94;
    int barHeight = 10;
    int spacing = 18;

    SDL_Color sectionColor = {160, 160, 180, 255};
    textRenderer.renderTextCentered("Mental State",
        m_panelX + m_panelWidth / 2, y, sectionColor, 11);
    y += 14;

    hlineRGBA(renderer, m_panelX + 10, m_panelX + m_panelWidth - 10,
              y, 60, 60, 80, 120);
    y += 8;

    SDL_Color labelColor = {160, 160, 180, 255};

    // Emotional state label
    {
        const char* stateStr = emotionalStateName(m_emotionalState);
        SDL_Color stateColor;
        switch (m_emotionalState) {
            case EmotionalState::Calm: stateColor = {100, 220, 100, 255}; break;
            case EmotionalState::Nervous: stateColor = {220, 220, 100, 255}; break;
            case EmotionalState::Afraid: stateColor = {220, 180, 50, 255}; break;
            case EmotionalState::Panicked: stateColor = {255, 120, 30, 255}; break;
            case EmotionalState::InPain: stateColor = {255, 80, 80, 255}; break;
            case EmotionalState::Stunned: stateColor = {200, 200, 80, 255}; break;
            case EmotionalState::Agonizing: stateColor = {255, 40, 40, 255}; break;
            case EmotionalState::Unconscious: stateColor = {140, 140, 160, 255}; break;
            case EmotionalState::Dead: stateColor = {100, 100, 100, 255}; break;
            default: stateColor = {200, 200, 200, 255}; break;
        }
        textRenderer.renderText("State:", m_panelX + 10, y, labelColor, 10);
        textRenderer.renderText(stateStr, barX, y, stateColor, 10);
    }
    y += spacing;

    // Fear bar
    {
        textRenderer.renderText("Fear", m_panelX + 10, y, labelColor, 10);
        boxRGBA(renderer, barX, y, barX + barWidth, y + barHeight, 35, 35, 45, 180);
        int fillWidth = static_cast<int>(barWidth * m_fearLevel);
        ColorRGBA fColor = ColorRGBA::lerp(ColorRGBA(80, 80, 200, 255),
                                            ColorRGBA(200, 50, 200, 255), m_fearLevel);
        boxRGBA(renderer, barX, y, barX + fillWidth, y + barHeight,
                fColor.r, fColor.g, fColor.b, 200);
    }
    y += spacing;

    // Pain bar
    {
        textRenderer.renderText("Pain", m_panelX + 10, y, labelColor, 10);
        boxRGBA(renderer, barX, y, barX + barWidth, y + barHeight, 35, 35, 45, 180);
        int fillWidth = static_cast<int>(barWidth * m_painLevel);
        ColorRGBA pColor = ColorRGBA::lerp(ColorRGBA(200, 200, 50, 255),
                                            ColorRGBA(255, 30, 30, 255), m_painLevel);
        boxRGBA(renderer, barX, y, barX + fillWidth, y + barHeight,
                pColor.r, pColor.g, pColor.b, 200);
    }
    y += spacing;

    // Adrenaline bar
    {
        textRenderer.renderText("Adrenaline", m_panelX + 10, y, labelColor, 10);
        boxRGBA(renderer, barX, y, barX + barWidth, y + barHeight, 35, 35, 45, 180);
        int fillWidth = static_cast<int>(barWidth * m_adrenaline);
        boxRGBA(renderer, barX, y, barX + fillWidth, y + barHeight,
                255, 200, 50, 200);
    }
}

void DamagePanel::renderBodyDiagram(SDL_Renderer* renderer, TextRenderer& textRenderer) {
    if (!m_damageSystem) return;

    int diagramX = m_panelX + m_panelWidth / 2;
    int diagramY = m_panelY + 280;

    // Section title
    SDL_Color sectionColor = {160, 160, 180, 255};
    textRenderer.renderTextCentered("Body Status",
        diagramX, m_panelY + 218, sectionColor, 11);

    // Separator
    hlineRGBA(renderer, m_panelX + 10, m_panelX + m_panelWidth - 10,
              m_panelY + 228, 60, 60, 80, 120);

    m_bodyDiagram.render(renderer, *m_damageSystem, textRenderer,
                         diagramX, diagramY, 1.2f);
}

void DamagePanel::renderInjuryLog(SDL_Renderer* renderer, TextRenderer& textRenderer) {
    int logY = m_panelY + 400;

    // Section title
    SDL_Color sectionColor = {160, 160, 180, 255};
    textRenderer.renderTextCentered("Injury Log",
        m_panelX + m_panelWidth / 2, logY, sectionColor, 11);

    // Separator
    hlineRGBA(renderer, m_panelX + 10, m_panelX + m_panelWidth - 10,
              logY + 10, 60, 60, 80, 120);

    int entryY = logY + 18;
    for (const auto& entry : m_injuryLog) {
        float alpha = std::min(1.0f, entry.fadeTimer / 2.0f);
        uint8_t a = static_cast<uint8_t>(alpha * 220);

        SDL_Color entryColor;
        if (entry.time < 1.0f) {
            // Flash red for new entries
            float flash = 1.0f - entry.time;
            entryColor = {
                static_cast<uint8_t>(220 + 35 * flash),
                static_cast<uint8_t>(180 * (1.0f - flash)),
                static_cast<uint8_t>(180 * (1.0f - flash)),
                a
            };
        } else {
            entryColor = {200, 200, 210, a};
        }

        // Truncate text to fit panel
        std::string displayText = entry.text;
        if (displayText.length() > 30) {
            displayText = displayText.substr(0, 27) + "...";
        }

        textRenderer.renderText(displayText, m_panelX + 12, entryY,
                               entryColor, 10);
        entryY += 14;

        if (entryY > m_panelY + m_panelHeight - 20) break;
    }
}

} // namespace sim
