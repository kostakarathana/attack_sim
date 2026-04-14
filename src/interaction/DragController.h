#pragma once
#include "MouseJointManager.h"
#include "math/Vec2.h"
#include "ragdoll/BodyPartType.h"
#include <SDL2/SDL.h>
#include <vector>

namespace sim {

class PhysicsWorld;
class Ragdoll;
class InputManager;

class DragController {
public:
    DragController() = default;

    void init(PhysicsWorld* world, Ragdoll* ragdoll);
    void update(const InputManager& input, float dt);
    void render(SDL_Renderer* renderer);

    bool isDragging() const { return m_jointManager.hasJoint(); }
    Vec2 getThrowVelocity() const { return m_throwVelocity; }
    BodyPartType getGrabbedPart() const { return m_grabbedPart; }

    void setZoom(float zoom, int screenW, int screenH) {
        m_zoom = zoom; m_screenW = screenW; m_screenH = screenH;
    }

private:
    void tryGrab(const Vec2& screenPos);
    void updateDrag(const Vec2& screenPos, float dt);
    void release();
    void calculateThrowVelocity();
    Vec2 adjustForZoom(const Vec2& screenPos) const;

    PhysicsWorld* m_world = nullptr;
    Ragdoll* m_ragdoll = nullptr;
    MouseJointManager m_jointManager;

    BodyPartType m_grabbedPart = BodyPartType::COUNT;
    Vec2 m_throwVelocity{0, 0};

    // Zoom
    float m_zoom = 1.0f;
    int m_screenW = 1920;
    int m_screenH = 1080;

    // Velocity tracking for throw
    static constexpr int VELOCITY_SAMPLES = 10;
    Vec2 m_positionHistory[VELOCITY_SAMPLES];
    float m_timeHistory[VELOCITY_SAMPLES];
    int m_historyIndex = 0;
    int m_historyCount = 0;

    // Visual feedback
    Vec2 m_grabScreenPos{0, 0};
    float m_grabTime = 0.0f;
};

} // namespace sim
