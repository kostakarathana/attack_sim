#pragma once

#include <SDL2/SDL.h>
#include <string>

namespace sim {

class Window {
public:
    Window();
    ~Window();

    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;

    bool init(const std::string& title, int width, int height);
    void shutdown();

    SDL_Window* getSDLWindow() const { return m_window; }
    SDL_Renderer* getSDLRenderer() const { return m_renderer; }

    int getWidth() const { return m_width; }
    int getHeight() const { return m_height; }

    bool isOpen() const { return m_isOpen; }
    void close() { m_isOpen = false; }

    void clear();
    void present();

private:
    SDL_Window* m_window = nullptr;
    SDL_Renderer* m_renderer = nullptr;
    int m_width = 0;
    int m_height = 0;
    bool m_isOpen = false;
};

} // namespace sim
