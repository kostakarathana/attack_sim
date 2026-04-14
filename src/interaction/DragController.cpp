#include "DragController.h"
#include "physics/PhysicsWorld.h"
#include "physics/PhysicsConversions.h"
#include "ragdoll/Ragdoll.h"
#include "ragdoll/BodyPart.h"
#include "core/InputManager.h"
#include "core/Constants.h"
#include "core/Event.h"
#include "core/EventBus.h"
#include <SDL2/SDL2_gfxPrimitives.h>
#include <cmath>

namespace sim {

void DragController::init(PhysicsWorld* world, Ragdoll* ragdoll) {
    m_world = world;
    m_ragdoll = ragdoll;
}

void DragController::update(const InputManager& input, float dt) {
    Vec2 mousePos = adjustForZoom(input.getMousePosition());

    // Require Command (⌘) key held to initiate grab
    bool cmdHeld = input.isKeyDown(SDL_SCANCODE_LGUI) || input.isKeyDown(SDL_SCANCODE_RGUI);

    if (input.isMouseButtonPressed(SDL_BUTTON_LEFT) && cmdHeld) {
        tryGrab(mousePos);
    }

    if (isDragging()) {
        if (input.isMouseButtonDown(SDL_BUTTON_LEFT)) {
            updateDrag(mousePos, dt);
        } else {
            calculateThrowVelocity();
            release();
        }
    }

    m_grabTime += dt;
}

Vec2 DragController::adjustForZoom(const Vec2& screenPos) const {
    float cx = m_screenW / 2.0f;
    float cy = m_screenH / 2.0f;
    return Vec2(
        (screenPos.x - cx) / m_zoom + cx,
        (screenPos.y - cy) / m_zoom + cy
    );
}

void DragController::tryGrab(const Vec2& screenPos) {
    if (!m_world || !m_ragdoll) return;

    b2Vec2 worldPos = toPhysics(screenPos);

    // Query physics world for body at mouse position
    b2Body* body = m_world->queryPoint(worldPos);
    if (!body) return;

    // Check if this body belongs to our ragdoll
    BodyPartType partType = BodyPartType::COUNT;
    for (const auto& part : m_ragdoll->getBodyParts()) {
        if (part && part->getBody() == body) {
            partType = part->getType();
            break;
        }
    }

    if (partType == BodyPartType::COUNT) return;

    m_grabbedPart = partType;
    m_jointManager.create(*m_world, body, worldPos);

    m_grabScreenPos = screenPos;
    m_grabTime = 0.0f;

    // Reset velocity history
    m_historyIndex = 0;
    m_historyCount = 0;

    // Publish grab event
    RagdollGrabbedEvent evt;
    evt.bodyPart = partType;
    evt.grabPoint = screenPos;
    EventBus::instance().publish(evt);
}

void DragController::updateDrag(const Vec2& screenPos, float dt) {
    b2Vec2 worldPos = toPhysics(screenPos);
    m_jointManager.update(worldPos);

    // Record position history for throw velocity
    m_positionHistory[m_historyIndex] = screenPos;
    m_timeHistory[m_historyIndex] = dt;
    m_historyIndex = (m_historyIndex + 1) % VELOCITY_SAMPLES;
    if (m_historyCount < VELOCITY_SAMPLES) {
        m_historyCount++;
    }
}

void DragController::release() {
    if (!m_world) return;

    // Publish release event
    RagdollReleasedEvent evt;
    evt.bodyPart = m_grabbedPart;
    evt.releaseVelocity = m_throwVelocity;
    EventBus::instance().publish(evt);

    // Apply throw velocity to the body
    b2Body* body = m_jointManager.getTargetBody();
    if (body) {
        b2Vec2 physVel(m_throwVelocity.x / PIXELS_PER_METER,
                       m_throwVelocity.y / PIXELS_PER_METER);

        // Clamp throw velocity
        float maxThrowSpeed = 30.0f; // m/s
        float speed = physVel.Length();
        if (speed > maxThrowSpeed) {
            physVel *= maxThrowSpeed / speed;
        }

        body->SetLinearVelocity(physVel);
    }

    m_jointManager.destroy(*m_world);
    m_grabbedPart = BodyPartType::COUNT;
    m_throwVelocity = Vec2(0, 0);
}

void DragController::calculateThrowVelocity() {
    if (m_historyCount < 2) {
        m_throwVelocity = Vec2(0, 0);
        return;
    }

    // Use recent samples to compute average velocity
    float totalDt = 0;
    Vec2 totalDisplacement(0, 0);

    int samplesUsed = std::min(m_historyCount, 5);
    int startIdx = (m_historyIndex - samplesUsed + VELOCITY_SAMPLES) % VELOCITY_SAMPLES;

    for (int i = 0; i < samplesUsed - 1; ++i) {
        int idx = (startIdx + i) % VELOCITY_SAMPLES;
        int nextIdx = (idx + 1) % VELOCITY_SAMPLES;

        totalDisplacement.x += m_positionHistory[nextIdx].x - m_positionHistory[idx].x;
        totalDisplacement.y += m_positionHistory[nextIdx].y - m_positionHistory[idx].y;
        totalDt += m_timeHistory[nextIdx];
    }

    if (totalDt > 0.0001f) {
        m_throwVelocity = Vec2(totalDisplacement.x / totalDt,
                                totalDisplacement.y / totalDt);

        // Apply throw multiplier for more satisfying throws
        float throwMultiplier = 1.5f;
        m_throwVelocity.x *= throwMultiplier;
        m_throwVelocity.y *= throwMultiplier;
    } else {
        m_throwVelocity = Vec2(0, 0);
    }
}

void DragController::render(SDL_Renderer* renderer) {
    if (!isDragging()) return;

    // Draw grab indicator
    b2Vec2 target = m_jointManager.getTarget();
    int tx = static_cast<int>(target.x * PIXELS_PER_METER);
    int ty = static_cast<int>(target.y * PIXELS_PER_METER);

    // Pulsing circle at grab point
    float pulse = 0.5f + 0.5f * std::sin(m_grabTime * 8.0f);
    int baseRadius = 8;
    int pulseRadius = baseRadius + static_cast<int>(4.0f * pulse);

    aacircleRGBA(renderer, tx, ty, pulseRadius,
                 255, 255, 255, static_cast<uint8_t>(100 + 80 * pulse));
    filledCircleRGBA(renderer, tx, ty, 3, 255, 255, 255, 200);

    // Line from body part center to grab point
    b2Body* body = m_jointManager.getTargetBody();
    if (body) {
        b2Vec2 center = body->GetPosition();
        int cx = static_cast<int>(center.x * PIXELS_PER_METER);
        int cy = static_cast<int>(center.y * PIXELS_PER_METER);
        aalineRGBA(renderer, cx, cy, tx, ty, 255, 255, 100, 80);
    }
}

} // namespace sim
