#include "Application.h"
#include "Constants.h"
#include "scene/GameScene.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <cstdio>

namespace sim {

Application* Application::s_instance = nullptr;

Application::Application() {
    s_instance = this;
}

Application::~Application() {
    shutdown();
    s_instance = nullptr;
}

Application& Application::instance() {
    return *s_instance;
}

bool Application::init() {
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER) != 0) {
        std::fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError());
        return false;
    }

    if (TTF_Init() != 0) {
        std::fprintf(stderr, "TTF_Init failed: %s\n", TTF_GetError());
        SDL_Quit();
        return false;
    }

    if (!m_window.init(WINDOW_TITLE, WINDOW_WIDTH, WINDOW_HEIGHT)) {
        TTF_Quit();
        SDL_Quit();
        return false;
    }

    m_scene = std::make_unique<GameScene>();
    if (!m_scene->init(m_window.getSDLRenderer(), m_window.getWidth(), m_window.getHeight())) {
        std::fprintf(stderr, "Failed to initialize game scene\n");
        return false;
    }

    m_running = true;
    return true;
}

void Application::run() {
    m_timer.reset();

    while (m_running && m_window.isOpen()) {
        m_input.preUpdate();
        processEvents();
        m_input.update();

        m_timer.tick();
        float dt = m_timer.getDeltaTime();

        // Fixed timestep physics
        m_timer.accumulate(dt);
        while (m_timer.shouldStep(PHYSICS_TIMESTEP)) {
            fixedUpdate(PHYSICS_TIMESTEP);
        }

        update(dt);
        render();
    }
}

void Application::processEvents() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        switch (event.type) {
            case SDL_QUIT:
                m_running = false;
                break;
            case SDL_KEYDOWN:
                if (event.key.keysym.scancode == SDL_SCANCODE_ESCAPE) {
                    m_running = false;
                }
                if (event.key.keysym.scancode == SDL_SCANCODE_R) {
                    // Reset scene
                    if (m_scene) {
                        m_scene->reset();
                    }
                }
                break;
            default:
                break;
        }
        m_input.handleEvent(event);
        if (m_scene) {
            m_scene->handleEvent(event);
        }
    }
}

void Application::update(float dt) {
    if (m_scene) {
        m_scene->update(dt, m_input);
    }
}

void Application::fixedUpdate(float dt) {
    if (m_scene) {
        m_scene->fixedUpdate(dt);
    }
}

void Application::render() {
    m_window.clear();

    if (m_scene) {
        m_scene->render(m_window.getSDLRenderer());
    }

    m_window.present();
}

void Application::shutdown() {
    m_scene.reset();
    m_window.shutdown();
    TTF_Quit();
    SDL_Quit();
}

} // namespace sim
