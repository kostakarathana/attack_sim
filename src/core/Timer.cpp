#include "Timer.h"

namespace sim {

Timer::Timer()
    : m_startTicks(SDL_GetPerformanceCounter())
    , m_lastTicks(m_startTicks)
    , m_deltaTime(0.0f)
    , m_totalTime(0.0f)
    , m_fps(0.0f)
    , m_fpsAccumulator(0.0f)
    , m_fpsFrameCount(0)
    , m_fpsUpdateInterval(0.5f)
    , m_accumulator(0.0f)
    , m_frameCount(0)
{
}

void Timer::reset() {
    m_startTicks = SDL_GetPerformanceCounter();
    m_lastTicks = m_startTicks;
    m_deltaTime = 0.0f;
    m_totalTime = 0.0f;
    m_accumulator = 0.0f;
    m_frameCount = 0;
}

void Timer::tick() {
    uint64_t currentTicks = SDL_GetPerformanceCounter();
    uint64_t freq = SDL_GetPerformanceFrequency();

    m_deltaTime = static_cast<float>(currentTicks - m_lastTicks) / static_cast<float>(freq);
    m_lastTicks = currentTicks;

    // Clamp delta time to prevent spiral of death
    if (m_deltaTime > 0.25f) {
        m_deltaTime = 0.25f;
    }

    m_totalTime += m_deltaTime;
    m_frameCount++;

    // FPS calculation
    m_fpsAccumulator += m_deltaTime;
    m_fpsFrameCount++;
    if (m_fpsAccumulator >= m_fpsUpdateInterval) {
        m_fps = static_cast<float>(m_fpsFrameCount) / m_fpsAccumulator;
        m_fpsAccumulator = 0.0f;
        m_fpsFrameCount = 0;
    }
}

void Timer::accumulate(float dt) {
    m_accumulator += dt;
}

bool Timer::shouldStep(float fixedDt) {
    if (m_accumulator >= fixedDt) {
        m_accumulator -= fixedDt;
        return true;
    }
    return false;
}

float Timer::getAlpha(float fixedDt) const {
    return m_accumulator / fixedDt;
}

} // namespace sim
