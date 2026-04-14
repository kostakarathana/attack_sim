#include "InputManager.h"
#include <cstring>

namespace sim {

InputManager::InputManager() {
    m_keyboardState = SDL_GetKeyboardState(nullptr);
    std::memset(m_prevKeyState, 0, sizeof(m_prevKeyState));
    std::memset(m_currKeyState, 0, sizeof(m_currKeyState));
}

void InputManager::preUpdate() {
    m_prevMouseButtons = m_mouseButtons;
    m_prevMousePos = m_mousePos;
    std::memcpy(m_prevKeyState, m_currKeyState, sizeof(m_prevKeyState));
}

void InputManager::update() {
    // Update mouse
    int mx, my;
    m_mouseButtons = SDL_GetMouseState(&mx, &my);
    m_mousePos = Vec2(static_cast<float>(mx), static_cast<float>(my));
    m_mouseDelta = m_mousePos - m_prevMousePos;

    // Smooth mouse velocity
    m_velocitySamples[m_velocityIndex] = m_mouseDelta;
    m_velocityIndex = (m_velocityIndex + 1) % VELOCITY_SAMPLES;

    Vec2 avgVel;
    for (int i = 0; i < VELOCITY_SAMPLES; ++i) {
        avgVel += m_velocitySamples[i];
    }
    m_mouseVelocity = avgVel * (1.0f / VELOCITY_SAMPLES);

    // Update keyboard
    std::memcpy(m_currKeyState, m_keyboardState, SDL_NUM_SCANCODES);
}

void InputManager::handleEvent(const SDL_Event& event) {
    // Events handled through SDL state polling in update()
}

bool InputManager::isMouseButtonDown(int button) const {
    return (m_mouseButtons & SDL_BUTTON(button)) != 0;
}

bool InputManager::isMouseButtonPressed(int button) const {
    return (m_mouseButtons & SDL_BUTTON(button)) != 0 &&
           (m_prevMouseButtons & SDL_BUTTON(button)) == 0;
}

bool InputManager::isMouseButtonReleased(int button) const {
    return (m_mouseButtons & SDL_BUTTON(button)) == 0 &&
           (m_prevMouseButtons & SDL_BUTTON(button)) != 0;
}

bool InputManager::isKeyDown(SDL_Scancode key) const {
    return m_currKeyState[key] != 0;
}

bool InputManager::isKeyPressed(SDL_Scancode key) const {
    return m_currKeyState[key] != 0 && m_prevKeyState[key] == 0;
}

bool InputManager::isKeyReleased(SDL_Scancode key) const {
    return m_currKeyState[key] == 0 && m_prevKeyState[key] != 0;
}

} // namespace sim
