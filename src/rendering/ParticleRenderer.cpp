#include "ParticleRenderer.h"
#include "particles/ParticleSystem.h"
#include "gore/BloodSystem.h"
#include "gore/BloodPool.h"
#include "gore/BloodSplatter.h"
#include "core/Constants.h"
#include "core/Types.h"
#include <SDL2/SDL2_gfxPrimitives.h>
#include <cmath>

namespace sim {

void ParticleRenderer::render(SDL_Renderer* renderer, const ParticleSystem& particleSystem) {
    renderParticles(renderer, particleSystem);
}

void ParticleRenderer::renderBloodEffects(SDL_Renderer* renderer, const BloodSystem& bloodSystem) {
    renderBloodPools(renderer, bloodSystem);
    renderBloodSplatters(renderer, bloodSystem);
}

void ParticleRenderer::renderParticles(SDL_Renderer* renderer, const ParticleSystem& particleSystem) {
    const auto& pool = particleSystem.getPool();

    pool.forEach([renderer](const Particle& particle) {
        if (particle.lifetime <= 0) return;

        float lifeRatio = particle.lifetime / particle.maxLifetime;
        float size = particle.startSize + (particle.endSize - particle.startSize) * (1.0f - lifeRatio);

        uint8_t alpha = static_cast<uint8_t>(particle.color.a * lifeRatio);
        if (alpha < 5) return;

        int px = static_cast<int>(particle.position.x);
        int py = static_cast<int>(particle.position.y);
        int r = std::max(1, static_cast<int>(size));

        if (r <= 1) {
            pixelRGBA(renderer, px, py,
                      particle.color.r, particle.color.g, particle.color.b, alpha);
        } else if (r <= 3) {
            filledCircleRGBA(renderer, px, py, r,
                             particle.color.r, particle.color.g, particle.color.b, alpha);
        } else {
            // Larger blood droplets with dark center and brighter edge
            filledCircleRGBA(renderer, px, py, r,
                             particle.color.r, particle.color.g, particle.color.b, alpha);
            // Dark wet center
            uint8_t dr = static_cast<uint8_t>(std::max(0, particle.color.r - 40));
            uint8_t dg = static_cast<uint8_t>(std::max(0, particle.color.g - 5));
            filledCircleRGBA(renderer, px, py, r - 1,
                             dr, dg, particle.color.b,
                             static_cast<uint8_t>(alpha * 0.7f));
            // Specular highlight on blood drop
            if (r > 4 && !particle.stoppedOnSurface) {
                filledCircleRGBA(renderer, px - 1, py - 1, 1,
                                 255, 200, 200, static_cast<uint8_t>(alpha * 0.3f));
            }
        }

        // Particle trail for fast-moving blood
        float speed = std::sqrt(particle.velocity.x * particle.velocity.x +
                                particle.velocity.y * particle.velocity.y);
        if (speed > 80.0f && r >= 2) {
            float trailLen = std::min(speed * 0.03f, 12.0f);
            float nx = -particle.velocity.x / speed;
            float ny = -particle.velocity.y / speed;
            int tx = static_cast<int>(px + nx * trailLen);
            int ty = static_cast<int>(py + ny * trailLen);
            // Multi-point trail for thickness
            thickLineRGBA(renderer, px, py, tx, ty,
                          std::max(1, r / 2),
                          particle.color.r, particle.color.g, particle.color.b,
                          static_cast<uint8_t>(alpha * 0.4f));
        }
    });
}

void ParticleRenderer::renderBloodPools(SDL_Renderer* renderer, const BloodSystem& bloodSystem) {
    const auto& pools = bloodSystem.getPoolManager().getPools();

    for (const auto& pool : pools) {
        if (pool.radius < 1.0f) continue;

        int px = static_cast<int>(pool.position.x);
        int py = static_cast<int>(pool.position.y);
        int rx = static_cast<int>(pool.radius * 1.6f);
        int ry = static_cast<int>(pool.radius * 0.45f);

        uint8_t alpha = static_cast<uint8_t>(pool.alpha * 255);
        if (alpha < 5) continue;

        // Outer stain ring (dried blood edge)
        filledEllipseRGBA(renderer, px, py, rx + 2, ry + 1,
                          45, 3, 3, static_cast<uint8_t>(alpha * 0.5f));

        // Main dark blood pool
        filledEllipseRGBA(renderer, px, py, rx, ry,
                          55, 5, 5, alpha);

        // Wet inner layer
        int innerRx = static_cast<int>(rx * 0.7f);
        int innerRy = static_cast<int>(ry * 0.7f);
        if (innerRx > 1 && innerRy > 1) {
            filledEllipseRGBA(renderer, px, py, innerRx, innerRy,
                              95, 8, 8, static_cast<uint8_t>(alpha * 0.8f));
        }

        // Bright center (fresh blood, surface tension)
        int centerRx = static_cast<int>(rx * 0.35f);
        int centerRy = static_cast<int>(ry * 0.35f);
        if (centerRx > 1 && centerRy > 1) {
            filledEllipseRGBA(renderer, px - static_cast<int>(rx * 0.05f),
                              py - static_cast<int>(ry * 0.1f),
                              centerRx, centerRy,
                              130, 15, 12, static_cast<uint8_t>(alpha * 0.6f));
        }

        // Specular reflection (wet surface)
        int hlRx = static_cast<int>(rx * 0.2f);
        int hlRy = static_cast<int>(ry * 0.2f);
        if (hlRx > 1 && hlRy > 1) {
            filledEllipseRGBA(renderer, px - static_cast<int>(rx * 0.25f),
                              py - static_cast<int>(ry * 0.2f),
                              hlRx, hlRy,
                              180, 40, 35, static_cast<uint8_t>(alpha * 0.2f));
        }
    }
}

void ParticleRenderer::renderBloodSplatters(SDL_Renderer* renderer, const BloodSystem& bloodSystem) {
    const auto& splatters = bloodSystem.getSplatterManager().getSplatters();

    for (const auto& splatter : splatters) {
        uint8_t alpha = static_cast<uint8_t>(splatter.alpha * 255);
        if (alpha < 5) continue;

        int px = static_cast<int>(splatter.position.x);
        int py = static_cast<int>(splatter.position.y);

        // Main splatter mark
        int size = static_cast<int>(splatter.size);
        filledCircleRGBA(renderer, px, py, size,
                         80, 8, 8, alpha);

        // Droplets
        for (const auto& drop : splatter.droplets) {
            int dx = static_cast<int>(px + drop.offsetX);
            int dy = static_cast<int>(py + drop.offsetY);
            int dr = std::max(1, static_cast<int>(drop.size));
            filledCircleRGBA(renderer, dx, dy, dr,
                             70, 5, 5, static_cast<uint8_t>(alpha * 0.8f));
        }
    }
}

} // namespace sim
