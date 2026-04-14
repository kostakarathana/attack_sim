#include "Renderer.h"
#include "ShapeDrawer.h"

namespace sim {

Renderer::Renderer() = default;
Renderer::~Renderer() = default;

void Renderer::init(SDL_Renderer* sdlRenderer, int screenWidth, int screenHeight) {
    m_renderer = sdlRenderer;
    m_camera.init(screenWidth, screenHeight);
    ShapeDrawer::setRenderer(sdlRenderer);
}

} // namespace sim
