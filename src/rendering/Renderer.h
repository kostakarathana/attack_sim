#pragma once

#include <SDL2/SDL.h>
#include "Camera.h"

namespace sim {

class Ragdoll;
class BloodSystem;
class DamageSystem;

class Renderer {
public:
    Renderer();
    ~Renderer();

    void init(SDL_Renderer* sdlRenderer, int screenWidth, int screenHeight);

    SDL_Renderer* getSDLRenderer() { return m_renderer; }
    Camera& getCamera() { return m_camera; }
    const Camera& getCamera() const { return m_camera; }

private:
    SDL_Renderer* m_renderer = nullptr;
    Camera m_camera;
};

} // namespace sim
