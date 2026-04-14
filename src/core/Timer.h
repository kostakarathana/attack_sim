#pragma once

#include <SDL2/SDL.h>

namespace sim {

class Timer {
public:
    Timer();

    void reset();
    void tick();

    float getDeltaTime() const { return m_deltaTime; }
    float getTotalTime() const { return m_totalTime; }
    float getFPS() const { return m_fps; }
    uint32_t getFrameCount() const { return m_frameCount; }

    // Fixed timestep accumulator
    void accumulate(float dt);
    bool shouldStep(float fixedDt);
    float getAlpha(float fixedDt) const;

private:
    uint64_t m_startTicks;
    uint64_t m_lastTicks;
    float m_deltaTime;
    float m_totalTime;
    float m_fps;
    float m_fpsAccumulator;
    int m_fpsFrameCount;
    float m_fpsUpdateInterval;
    float m_accumulator;
    uint32_t m_frameCount;
};

} // namespace sim
