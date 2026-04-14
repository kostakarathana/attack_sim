#pragma once

#include "physics/PhysicsWorld.h"
#include "ragdoll/Ragdoll.h"
#include "ragdoll/RagdollFactory.h"
#include "damage/DamageSystem.h"
#include "gore/BloodSystem.h"
#include "rendering/Renderer.h"
#include "rendering/RagdollRenderer.h"
#include "rendering/RoomRenderer.h"
#include "rendering/ParticleRenderer.h"
#include "interaction/DragController.h"
#include "ui/UIManager.h"
#include "room/Room.h"
#include "ai/BehaviorSystem.h"
#include <SDL2/SDL.h>
#include <memory>

namespace sim {

class InputManager;

class GameScene {
public:
    GameScene();
    ~GameScene();

    GameScene(const GameScene&) = delete;
    GameScene& operator=(const GameScene&) = delete;

    bool init(SDL_Renderer* renderer, int screenWidth, int screenHeight);
    void shutdown();
    void reset();

    void handleEvent(const SDL_Event& event);
    void update(float dt, const InputManager& input);
    void fixedUpdate(float dt);
    void render(SDL_Renderer* renderer);

private:
    void createRagdoll();

    // Systems
    PhysicsWorld m_physicsWorld;
    DamageSystem m_damageSystem;
    BloodSystem m_bloodSystem;
    BehaviorSystem m_behaviorSystem;
    Room m_room;

    // Ragdoll
    std::unique_ptr<Ragdoll> m_ragdoll;

    // Interaction
    DragController m_dragController;

    // Rendering
    Renderer m_renderer;
    RagdollRenderer m_ragdollRenderer;
    RoomRenderer m_roomRenderer;
    ParticleRenderer m_particleRenderer;

    // UI
    UIManager m_uiManager;

    // State
    bool m_initialized = false;
    bool m_debugDraw = false;
    int m_screenWidth = 0;
    int m_screenHeight = 0;
    float m_zoom = 1.0f;
};

} // namespace sim
