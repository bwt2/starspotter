#ifndef L_TIMER_HPP
#define L_TIMER_HPP

#include <cstdint>
#include <SDL3/SDL_timer.h>

class LTimer
{
public:
    // Initializes variables
    LTimer();

    // The various clock actions
    void start();
    void stop();
    void pause();
    void unpause();

    // Gets the timer's time
    std::uint64_t getTicksNS();

    // Checks the status of the timer
    bool isStarted();
    bool isPaused();

private:
    // The clock time when the timer started
    std::uint64_t mStartTicks;

    // The ticks stored when the timer was paused
    std::uint64_t mPausedTicks;

    // The timer status
    bool mPaused;
    bool mStarted;
};

#endif