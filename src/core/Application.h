#pragma once

#include "Window.h"
#include "Timer.h"
#include "InputManager.h"
#include <memory>

namespace sim {

class GameScene;

class Application {
public:
    Application();
    ~Application();

    Application(const Application&) = delete;
    Application& operator=(const Application&) = delete;

    bool init();
    void run();
    void shutdown();

    Window& getWindow() { return m_window; }
    InputManager& getInput() { return m_input; }
    Timer& getTimer() { return m_timer; }

    static Application& instance();

private:
    void processEvents();
    void update(float dt);
    void fixedUpdate(float dt);
    void render();

    Window m_window;
    Timer m_timer;
    InputManager m_input;

    std::unique_ptr<GameScene> m_scene;

    bool m_running = false;

    static Application* s_instance;
};

} // namespace sim
