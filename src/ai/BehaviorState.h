#pragma once

namespace sim {

// Emotional/behavioral states the human can be in
enum class EmotionalState {
    Calm,           // Default state - standing idle
    Nervous,        // Sensing danger, fidgeting
    Afraid,         // Actively scared, trying to move away
    Panicked,       // Full panic, desperate to flee
    InPain,         // Reacting to pain, guarding wounded area
    Stunned,        // Momentarily dazed from impact
    Agonizing,      // Extreme pain, writhing
    Unconscious,    // Passed out
    Dead            // No longer responsive
};

enum class BehaviorAction {
    Idle,           // Standing still
    LookAround,    // Nervous looking
    GuardWound,    // Protecting injured area with arms
    Flinch,         // Recoil from impact
    Stagger,        // Stumbling from hit
    FleeLeft,       // Running/crawling left
    FleeRight,      // Running/crawling right
    Crawl,          // Too injured to walk, trying to crawl
    CurlUp,         // Fetal position, protecting head
    Writhe,         // Rolling/thrashing in pain
    Limp,           // Walking with injured leg
    Collapse,       // Falling down
    None            // No action (unconscious/dead)
};

inline const char* emotionalStateName(EmotionalState state) {
    switch (state) {
        case EmotionalState::Calm:        return "Calm";
        case EmotionalState::Nervous:     return "Nervous";
        case EmotionalState::Afraid:      return "Afraid";
        case EmotionalState::Panicked:    return "Panicked";
        case EmotionalState::InPain:      return "In Pain";
        case EmotionalState::Stunned:     return "Stunned";
        case EmotionalState::Agonizing:   return "Agonizing";
        case EmotionalState::Unconscious: return "Unconscious";
        case EmotionalState::Dead:        return "Dead";
        default: return "Unknown";
    }
}

} // namespace sim
