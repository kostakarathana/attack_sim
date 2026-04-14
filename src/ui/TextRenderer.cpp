#include "TextRenderer.h"
#include <iostream>
#include <filesystem>

namespace sim {

TextRenderer::~TextRenderer() {
    shutdown();
}

bool TextRenderer::init(SDL_Renderer* renderer) {
    m_renderer = renderer;

    if (TTF_WasInit() == 0) {
        if (TTF_Init() < 0) {
            std::cerr << "TTF_Init failed: " << TTF_GetError() << std::endl;
            return false;
        }
    }

    m_initialized = true;

    // Try common system font paths on macOS
    std::vector<std::string> fontPaths = {
        "/System/Library/Fonts/Helvetica.ttc",
        "/System/Library/Fonts/SFNSMono.ttf",
        "/System/Library/Fonts/Menlo.ttc",
        "/Library/Fonts/Arial.ttf",
        "/System/Library/Fonts/Geneva.ttf",
        "/System/Library/Fonts/Monaco.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
        "/usr/share/fonts/TTF/DejaVuSans.ttf"
    };

    for (const auto& path : fontPaths) {
        if (std::filesystem::exists(path)) {
            m_fontPath = path;
            m_fontAvailable = true;
            break;
        }
    }

    if (!m_fontAvailable) {
        std::cerr << "Warning: No system font found. Text rendering disabled." << std::endl;
    }

    return true;
}

void TextRenderer::shutdown() {
    for (auto& [size, font] : m_fonts) {
        if (font) TTF_CloseFont(font);
    }
    m_fonts.clear();
    m_initialized = false;
}

TTF_Font* TextRenderer::getFont(int size) {
    if (!m_fontAvailable) return nullptr;

    auto it = m_fonts.find(size);
    if (it != m_fonts.end()) return it->second;

    TTF_Font* font = TTF_OpenFont(m_fontPath.c_str(), size);
    if (!font) {
        std::cerr << "Failed to load font at size " << size << ": "
                  << TTF_GetError() << std::endl;
        return nullptr;
    }

    m_fonts[size] = font;
    return font;
}

void TextRenderer::renderText(const std::string& text, int x, int y,
                               SDL_Color color, int fontSize) {
    if (!m_initialized || text.empty()) return;

    TTF_Font* font = getFont(fontSize);
    if (!font) {
        // Fallback: draw a small rectangle to indicate text position
        SDL_Rect rect = {x, y, static_cast<int>(text.length()) * 7, fontSize};
        SDL_SetRenderDrawColor(m_renderer, color.r, color.g, color.b, color.a);
        SDL_RenderDrawRect(m_renderer, &rect);
        return;
    }

    SDL_Surface* surface = TTF_RenderUTF8_Blended(font, text.c_str(), color);
    if (!surface) return;

    SDL_Texture* texture = SDL_CreateTextureFromSurface(m_renderer, surface);
    if (texture) {
        SDL_Rect dstRect = {x, y, surface->w, surface->h};
        SDL_RenderCopy(m_renderer, texture, nullptr, &dstRect);
        SDL_DestroyTexture(texture);
    }

    SDL_FreeSurface(surface);
}

void TextRenderer::renderTextCentered(const std::string& text, int x, int y,
                                       SDL_Color color, int fontSize) {
    int w = 0, h = 0;
    getTextSize(text, fontSize, w, h);
    renderText(text, x - w / 2, y - h / 2, color, fontSize);
}

void TextRenderer::getTextSize(const std::string& text, int fontSize, int& w, int& h) {
    TTF_Font* font = getFont(fontSize);
    if (font) {
        TTF_SizeUTF8(font, text.c_str(), &w, &h);
    } else {
        w = static_cast<int>(text.length()) * 7;
        h = fontSize;
    }
}

} // namespace sim
