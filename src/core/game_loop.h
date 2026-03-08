#pragma once

#include "core/timer.h"
#include "core/state_machine.h"
#include "rendering/renderer.h"
#include "rendering/text_renderer.h"
#include "input/input_manager.h"
#include <SDL3/SDL.h>

namespace mnt {

class GameLoop {
public:
    bool init(const char* title, int width, int height);
    void shutdown();
    void run();

    StateMachine& state_machine() { return state_machine_; }

private:
    void poll_events();

    SDL_Window* window_ = nullptr;
    SDL_GLContext gl_context_ = nullptr;

    Timer timer_;
    Renderer renderer_;
    TextRenderer text_renderer_;
    InputManager input_manager_;
    StateMachine state_machine_;

    bool running_ = false;
};

} // namespace mnt
