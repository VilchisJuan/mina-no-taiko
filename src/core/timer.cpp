#include "core/timer.h"
#include <SDL3/SDL.h>

namespace mnt {

uint64_t Timer::frequency_ = 0;

Timer::Timer() {
    if (frequency_ == 0) {
        frequency_ = SDL_GetPerformanceFrequency();
    }
    start_ticks_ = SDL_GetPerformanceCounter();
}

void Timer::reset() {
    start_ticks_ = SDL_GetPerformanceCounter();
}

int64_t Timer::elapsed_us() const {
    uint64_t now = SDL_GetPerformanceCounter();
    uint64_t delta = now - start_ticks_;
    return static_cast<int64_t>((delta * 1'000'000) / frequency_);
}

} // namespace mnt
