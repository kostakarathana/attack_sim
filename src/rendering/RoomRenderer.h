#pragma once
#include <SDL2/SDL.h>

namespace sim {

class Room;

class RoomRenderer {
public:
    void render(SDL_Renderer* renderer, const Room& room);

private:
    void renderFloor(SDL_Renderer* renderer, const Room& room);
    void renderWalls(SDL_Renderer* renderer, const Room& room);
    void renderCeiling(SDL_Renderer* renderer, const Room& room);
    void renderBackground(SDL_Renderer* renderer, const Room& room);
    void renderGridLines(SDL_Renderer* renderer, const Room& room);
};

} // namespace sim
