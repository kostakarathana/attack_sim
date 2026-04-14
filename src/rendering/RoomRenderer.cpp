#include "RoomRenderer.h"
#include "room/Room.h"
#include "core/Constants.h"
#include "core/Types.h"
#include <SDL2/SDL2_gfxPrimitives.h>

namespace sim {

void RoomRenderer::render(SDL_Renderer* renderer, const Room& room) {
    renderBackground(renderer, room);
    renderGridLines(renderer, room);
    renderFloor(renderer, room);
    renderWalls(renderer, room);
    renderCeiling(renderer, room);
}

void RoomRenderer::renderBackground(SDL_Renderer* renderer, const Room& room) {
    // Subtle gradient background
    int left = static_cast<int>(room.getLeft());
    int right = static_cast<int>(room.getRight());
    int top = static_cast<int>(room.getTop());
    int bottom = static_cast<int>(room.getBottom());

    // Base room color - warm gray
    boxRGBA(renderer, left, top, right, bottom, 180, 175, 168, 255);

    // Subtle vignette darkening near walls
    int vignetteSize = 40;

    // Left wall shadow
    for (int i = 0; i < vignetteSize; ++i) {
        uint8_t alpha = static_cast<uint8_t>((vignetteSize - i) * 2);
        vlineRGBA(renderer, left + i, top, bottom, 0, 0, 0, alpha);
    }
    // Right wall shadow
    for (int i = 0; i < vignetteSize; ++i) {
        uint8_t alpha = static_cast<uint8_t>((vignetteSize - i) * 2);
        vlineRGBA(renderer, right - i, top, bottom, 0, 0, 0, alpha);
    }
    // Top shadow
    for (int i = 0; i < vignetteSize; ++i) {
        uint8_t alpha = static_cast<uint8_t>((vignetteSize - i) * 2);
        hlineRGBA(renderer, left, right, top + i, 0, 0, 0, alpha);
    }
}

void RoomRenderer::renderGridLines(SDL_Renderer* renderer, const Room& room) {
    int left = static_cast<int>(room.getLeft());
    int right = static_cast<int>(room.getRight());
    int top = static_cast<int>(room.getTop());
    int bottom = static_cast<int>(room.getBottom());

    float meterPx = PIXELS_PER_METER;

    // Vertical lines
    for (float x = left; x <= right; x += meterPx) {
        int ix = static_cast<int>(x);
        aalineRGBA(renderer, ix, top, ix, bottom, 160, 155, 148, 40);
    }
    // Horizontal lines
    for (float y = top; y <= bottom; y += meterPx) {
        int iy = static_cast<int>(y);
        aalineRGBA(renderer, left, iy, right, iy, 160, 155, 148, 40);
    }
}

void RoomRenderer::renderFloor(SDL_Renderer* renderer, const Room& room) {
    int left = static_cast<int>(room.getLeft());
    int right = static_cast<int>(room.getRight());
    int bottom = static_cast<int>(room.getBottom());
    int floorThickness = static_cast<int>(room.getWallThickness() * PIXELS_PER_METER);

    // Main floor
    boxRGBA(renderer, left, bottom, right, bottom + floorThickness,
            90, 80, 70, 255);

    // Floor surface line
    thickLineRGBA(renderer, left, bottom, right, bottom,
                  60, 55, 50, 255, 3);

    // Floor highlight
    aalineRGBA(renderer, left, bottom + 1, right, bottom + 1,
               110, 100, 90, 100);

    // Floor planks
    float plankWidth = PIXELS_PER_METER * 0.8f;
    for (float x = left; x < right; x += plankWidth) {
        int ix = static_cast<int>(x);
        aalineRGBA(renderer, ix, bottom, ix, bottom + floorThickness,
                   70, 62, 55, 60);
    }
}

void RoomRenderer::renderWalls(SDL_Renderer* renderer, const Room& room) {
    int left = static_cast<int>(room.getLeft());
    int right = static_cast<int>(room.getRight());
    int top = static_cast<int>(room.getTop());
    int bottom = static_cast<int>(room.getBottom());
    int wallThickness = static_cast<int>(room.getWallThickness() * PIXELS_PER_METER);

    // Left wall
    boxRGBA(renderer, left - wallThickness, top, left, bottom,
            100, 92, 82, 255);
    // Left wall inner edge
    thickLineRGBA(renderer, left, top, left, bottom,
                  70, 65, 58, 255, 2);

    // Right wall
    boxRGBA(renderer, right, top, right + wallThickness, bottom,
            100, 92, 82, 255);
    // Right wall inner edge
    thickLineRGBA(renderer, right, top, right, bottom,
                  70, 65, 58, 255, 2);

    // Baseboard left
    int bbHeight = 12;
    boxRGBA(renderer, left, bottom - bbHeight, left + 8, bottom,
            70, 62, 55, 255);
    // Baseboard right
    boxRGBA(renderer, right - 8, bottom - bbHeight, right, bottom,
            70, 62, 55, 255);
}

void RoomRenderer::renderCeiling(SDL_Renderer* renderer, const Room& room) {
    int left = static_cast<int>(room.getLeft());
    int right = static_cast<int>(room.getRight());
    int top = static_cast<int>(room.getTop());
    int wallThickness = static_cast<int>(room.getWallThickness() * PIXELS_PER_METER);

    // Ceiling
    boxRGBA(renderer, left, top - wallThickness, right, top,
            110, 105, 98, 255);

    // Ceiling edge
    thickLineRGBA(renderer, left, top, right, top,
                  80, 75, 68, 255, 2);
}

} // namespace sim
