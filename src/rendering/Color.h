#pragma once

#include <SDL2/SDL.h>
#include "core/Types.h"

namespace sim {

// Color constants used in rendering
namespace RenderColors {
    inline SDL_Color toSDL(const ColorRGBA& c) {
        return {c.r, c.g, c.b, c.a};
    }

    inline void setDrawColor(SDL_Renderer* r, const ColorRGBA& c) {
        SDL_SetRenderDrawColor(r, c.r, c.g, c.b, c.a);
    }
}

} // namespace sim
