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
    void render_fps_overlay();

    SDL_Window* window_ = nullptr;
    SDL_GLContext gl_context_ = nullptr;

    Timer timer_;
    Renderer renderer_;
    TextRenderer text_renderer_;
    InputManager input_manager_;
    StateMachine state_machine_;

    bool running_ = false;

    // FPS counter (toggled with F3)
    bool show_fps_ = false;
    int fps_frame_count_ = 0;
    int64_t fps_accumulator_ = 0;
    int fps_display_value_ = 0;
};

} // namespace mnt
