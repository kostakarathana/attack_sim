#pragma once
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <string>
#include <unordered_map>

namespace sim {

class TextRenderer {
public:
    TextRenderer() = default;
    ~TextRenderer();

    bool init(SDL_Renderer* renderer);
    void shutdown();

    void renderText(const std::string& text, int x, int y,
                    SDL_Color color, int fontSize = 14);
    void renderTextCentered(const std::string& text, int x, int y,
                            SDL_Color color, int fontSize = 14);
    void getTextSize(const std::string& text, int fontSize, int& w, int& h);

private:
    TTF_Font* getFont(int size);

    SDL_Renderer* m_renderer = nullptr;
    std::unordered_map<int, TTF_Font*> m_fonts;
    std::string m_fontPath;
    bool m_initialized = false;
    bool m_fontAvailable = false;
};

} // namespace sim
