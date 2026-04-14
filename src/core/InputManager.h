#pragma once

#include <SDL2/SDL.h>
#include "math/Vec2.h"

namespace sim {

class InputManager {
public:
    InputManager();

    void update();
    void handleEvent(const SDL_Event& event);

    // Mouse state
    Vec2 getMousePosition() const { return m_mousePos; }
    Vec2 getMouseDelta() const { return m_mouseDelta; }
    Vec2 getMouseVelocity() const { return m_mouseVelocity; }

    bool isMouseButtonDown(int button) const;
    bool isMouseButtonPressed(int button) const;
    bool isMouseButtonReleased(int button) const;

    // Keyboard state
    bool isKeyDown(SDL_Scancode key) const;
    bool isKeyPressed(SDL_Scancode key) const;
    bool isKeyReleased(SDL_Scancode key) const;

    // Pre-frame update
    void preUpdate();

private:
    Vec2 m_mousePos;
    Vec2 m_prevMousePos;
    Vec2 m_mouseDelta;
    Vec2 m_mouseVelocity;

    uint32_t m_mouseButtons = 0;
    uint32_t m_prevMouseButtons = 0;

    const uint8_t* m_keyboardState = nullptr;
    uint8_t m_prevKeyState[SDL_NUM_SCANCODES] = {};
    uint8_t m_currKeyState[SDL_NUM_SCANCODES] = {};

    // Velocity smoothing
    static constexpr int VELOCITY_SAMPLES = 5;
    Vec2 m_velocitySamples[VELOCITY_SAMPLES] = {};
    int m_velocityIndex = 0;
};

} // namespace sim
