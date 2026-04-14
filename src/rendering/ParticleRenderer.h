#pragma once
#include <SDL2/SDL.h>

namespace sim {

class ParticleSystem;
class BloodSystem;

class ParticleRenderer {
public:
    void render(SDL_Renderer* renderer, const ParticleSystem& particleSystem);
    void renderBloodEffects(SDL_Renderer* renderer, const BloodSystem& bloodSystem);

private:
    void renderParticles(SDL_Renderer* renderer, const ParticleSystem& particleSystem);
    void renderBloodPools(SDL_Renderer* renderer, const BloodSystem& bloodSystem);
    void renderBloodSplatters(SDL_Renderer* renderer, const BloodSystem& bloodSystem);
};

} // namespace sim
