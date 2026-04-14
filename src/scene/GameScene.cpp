#include "GameScene.h"
#include "core/InputManager.h"
#include "core/Constants.h"
#include "core/EventBus.h"
#include "physics/PhysicsConversions.h"
#include "ragdoll/AnatomyConfig.h"
#include "math/MathUtils.h"
#include <cstdio>

namespace sim {

GameScene::GameScene() = default;

GameScene::~GameScene() {
    shutdown();
}

bool GameScene::init(SDL_Renderer* renderer, int screenWidth, int screenHeight) {
    m_screenWidth = screenWidth;
    m_screenHeight = screenHeight;

    // Initialize physics
    m_physicsWorld.init();

    // Create room (static bodies for walls/floor/ceiling)
    m_room.create(m_physicsWorld);

    // Initialize damage system
    m_damageSystem.init();

    // Initialize blood system with floor position
    m_bloodSystem.init(m_room.getFloorY());

    // Create the ragdoll in the center of the room
    createRagdoll();

    // Initialize drag controller
    m_dragController.init(&m_physicsWorld, m_ragdoll.get());

    // Initialize behavior system
    m_behaviorSystem.init(m_ragdoll.get(), &m_physicsWorld, &m_room);

    // Initialize renderer
    m_renderer.init(renderer, screenWidth, screenHeight);

    // Initialize UI
    if (!m_uiManager.init(renderer, screenWidth)) {
        std::fprintf(stderr, "Warning: UI initialization failed\n");
    }

    m_initialized = true;
    return true;
}

void GameScene::shutdown() {
    if (!m_initialized) return;

    m_uiManager.shutdown();

    if (m_ragdoll) {
        m_ragdoll->destroy(m_physicsWorld);
        m_ragdoll.reset();
    }

    m_room.destroy(m_physicsWorld);
    m_initialized = false;
}

void GameScene::reset() {
    // Destroy old ragdoll
    if (m_ragdoll) {
        m_ragdoll->destroy(m_physicsWorld);
        m_ragdoll.reset();
    }

    // Reset systems
    m_damageSystem.reset();
    m_bloodSystem.reset();
    m_behaviorSystem.reset();

    // Recreate ragdoll
    createRagdoll();
    m_dragController.init(&m_physicsWorld, m_ragdoll.get());
    m_behaviorSystem.init(m_ragdoll.get(), &m_physicsWorld, &m_room);
}

void GameScene::createRagdoll() {
    // Place ragdoll standing on the floor in the center of the room
    Vec2 center = m_room.getCenter();
    float spawnX = center.x * METERS_PER_PIXEL;

    // Upper torso center is the ragdoll reference point
    float upperTorsoFromFeet = LOWER_TORSO_HEIGHT + UPPER_LEG_HEIGHT +
                                LOWER_LEG_HEIGHT + FOOT_HEIGHT + UPPER_TORSO_HEIGHT / 2;
    float floorY = m_room.getFloorY() * METERS_PER_PIXEL;
    float spawnY = floorY - upperTorsoFromFeet - 0.02f; // tiny gap above floor

    m_ragdoll = RagdollFactory::create(m_physicsWorld, spawnX, spawnY);
}

void GameScene::handleEvent(const SDL_Event& event) {
    if (event.type == SDL_KEYDOWN) {
        switch (event.key.keysym.scancode) {
            case SDL_SCANCODE_F1:
                m_debugDraw = !m_debugDraw;
                m_ragdollRenderer.setDebugDraw(m_debugDraw);
                break;
            default:
                break;
        }
    }
    // Scroll wheel zoom
    if (event.type == SDL_MOUSEWHEEL) {
        float scrollAmount = event.wheel.y * 0.08f;
        m_zoom = clampf(m_zoom + scrollAmount * m_zoom, 0.3f, 3.0f);
    }
}

void GameScene::update(float dt, const InputManager& input) {
    if (!m_initialized || !m_ragdoll) return;

    // Update drag interaction with zoom-adjusted mouse
    m_dragController.setZoom(m_zoom, m_screenWidth, m_screenHeight);
    bool wasDragging = m_dragController.isDragging();
    m_dragController.update(input, dt);
    bool isDragging = m_dragController.isDragging();

    // Notify behavior system of grab/release
    if (isDragging && !wasDragging) {
        m_behaviorSystem.onGrabbed();
    } else if (!isDragging && wasDragging) {
        m_behaviorSystem.onReleased();
    }

    // Update ragdoll
    m_ragdoll->update(dt);

    // Update damage from collision impacts
    m_damageSystem.update(dt, *m_ragdoll, *m_physicsWorld.getCollisionListener());

    // Update behavior AI
    m_behaviorSystem.update(dt, m_damageSystem);

    // Update blood effects
    m_bloodSystem.update(dt, *m_ragdoll);

    // Update UI
    m_uiManager.update(m_damageSystem, *m_ragdoll, dt, &m_behaviorSystem);
}

void GameScene::fixedUpdate(float dt) {
    if (!m_initialized) return;

    // Step physics
    m_physicsWorld.step(dt);
}

void GameScene::render(SDL_Renderer* renderer) {
    if (!m_initialized || !m_ragdoll) return;

    // Apply centered zoom via viewport + scale
    int vpW = static_cast<int>(m_screenWidth * m_zoom);
    int vpH = static_cast<int>(m_screenHeight * m_zoom);
    int vpX = (m_screenWidth - vpW) / 2;
    int vpY = (m_screenHeight - vpH) / 2;
    SDL_Rect viewport = {vpX, vpY, vpW, vpH};
    SDL_RenderSetViewport(renderer, &viewport);
    SDL_RenderSetScale(renderer, m_zoom, m_zoom);

    // 1. Render room background
    m_roomRenderer.render(renderer, m_room);

    // 2. Render blood pools and splatters (behind ragdoll)
    m_particleRenderer.renderBloodEffects(renderer, m_bloodSystem);

    // 3. Render the ragdoll
    m_ragdollRenderer.render(renderer, *m_ragdoll, m_damageSystem,
                              m_behaviorSystem.getExpression(),
                              m_behaviorSystem.getEmotionalState());

    // 4. Render blood particles (in front of ragdoll)
    m_particleRenderer.render(renderer, m_bloodSystem.getParticleSystem());

    // 5. Render drag indicator
    m_dragController.render(renderer);

    // Reset zoom for UI rendering
    SDL_RenderSetViewport(renderer, nullptr);
    SDL_RenderSetScale(renderer, 1.0f, 1.0f);

    // 6. Render UI overlay
    m_uiManager.render(renderer);
}

} // namespace sim
