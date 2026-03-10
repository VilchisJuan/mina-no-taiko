#include "core/game_loop.h"
#include <glad/glad.h>
#include <SDL3/SDL.h>
#include <thread>
#include <cstdio>

namespace mnt {

bool GameLoop::init(const char* title, int width, int height) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("SDL_Init failed: %s", SDL_GetError());
        return false;
    }

    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);

    window_ = SDL_CreateWindow(title, width, height,
                               SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE |
                               SDL_WINDOW_MAXIMIZED);
    if (!window_) {
        SDL_Log("SDL_CreateWindow failed: %s", SDL_GetError());
        return false;
    }

    gl_context_ = SDL_GL_CreateContext(window_);
    if (!gl_context_) {
        SDL_Log("SDL_GL_CreateContext failed: %s", SDL_GetError());
        return false;
    }

    if (!gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress)) {
        SDL_Log("Failed to initialize GLAD");
        return false;
    }

    SDL_GL_SetSwapInterval(0); // VSync off for lowest latency

    // Get actual window size (may differ from requested if maximized)
    int actual_w, actual_h;
    SDL_GetWindowSize(window_, &actual_w, &actual_h);
    glViewport(0, 0, actual_w, actual_h);

    if (!renderer_.init(actual_w, actual_h)) {
        SDL_Log("Renderer init failed");
        return false;
    }

    if (!text_renderer_.init(renderer_)) {
        SDL_Log("TextRenderer init failed");
        return false;
    }

    return true;
}

void GameLoop::shutdown() {
    text_renderer_.shutdown();
    renderer_.shutdown();

    if (gl_context_) {
        SDL_GL_DestroyContext(gl_context_);
        gl_context_ = nullptr;
    }
    if (window_) {
        SDL_DestroyWindow(window_);
        window_ = nullptr;
    }
    SDL_Quit();
}

void GameLoop::run() {
    constexpr int64_t FIXED_TIMESTEP_US = 1000; // 1ms = 1000Hz
    constexpr int64_t MAX_FRAME_TIME_US = 50'000; // 50ms cap
    constexpr int64_t TARGET_FRAME_US = 6944; // ~144 FPS

    running_ = true;
    timer_.reset();
    Timer frame_timer;

    while (running_ && !state_machine_.should_quit()) {
        frame_timer.reset();

        int64_t frame_time = timer_.elapsed_us();
        timer_.reset();

        if (frame_time > MAX_FRAME_TIME_US) {
            frame_time = MAX_FRAME_TIME_US;
        }

        static int64_t accumulator = 0;
        accumulator += frame_time;

        input_manager_.begin_frame();
        poll_events();

        // F3 toggles FPS overlay
        if (input_manager_.is_key_pressed(SDL_SCANCODE_F3)) {
            show_fps_ = !show_fps_;
        }

        state_machine_.handle_input(input_manager_);

        while (accumulator >= FIXED_TIMESTEP_US) {
            state_machine_.update(FIXED_TIMESTEP_US);
            accumulator -= FIXED_TIMESTEP_US;
        }

        renderer_.begin_frame();
        state_machine_.render(renderer_, text_renderer_);
        if (show_fps_) {
            render_fps_overlay();
        }
        renderer_.end_frame();

        SDL_GL_SwapWindow(window_);

        // FPS counter: update every 500ms for stable readout
        ++fps_frame_count_;
        fps_accumulator_ += frame_time;
        constexpr int64_t FPS_UPDATE_INTERVAL_US = 500'000;
        if (fps_accumulator_ >= FPS_UPDATE_INTERVAL_US) {
            fps_display_value_ = static_cast<int>(
                static_cast<int64_t>(fps_frame_count_) * 1'000'000 / fps_accumulator_);
            fps_frame_count_ = 0;
            fps_accumulator_ = 0;
        }

        // Frame rate limiter: sleep remaining time to hit ~144 FPS
        int64_t elapsed = frame_timer.elapsed_us();
        if (elapsed < TARGET_FRAME_US) {
            int64_t sleep_us = TARGET_FRAME_US - elapsed;
            // Sleep most of it, busy-wait the rest for precision
            if (sleep_us > 1500) {
                std::this_thread::sleep_for(
                    std::chrono::microseconds(sleep_us - 1000));
            }
            while (frame_timer.elapsed_us() < TARGET_FRAME_US) {
                // busy-wait for precise timing
            }
        }
    }
}

void GameLoop::render_fps_overlay() {
    char buf[16];
    std::snprintf(buf, sizeof(buf), "FPS: %d", fps_display_value_);

    float scale = 2.0f;
    float padding = 8.0f;
    float text_w = text_renderer_.measure_width(buf, scale);
    float text_h = 8.0f * scale; // 8px glyph height * scale

    // Top-right corner with a dark background for readability
    float x = static_cast<float>(renderer_.window_width()) - text_w - padding * 2.0f;
    float y = padding;

    renderer_.draw_quad({x, y}, {text_w + padding * 2.0f, text_h + padding},
                        {0.0f, 0.0f, 0.0f, 0.65f}, 6.0f);
    renderer_.flush();

    text_renderer_.draw_text(renderer_, buf,
                             {x + padding, y + padding * 0.5f},
                             scale, {0.0f, 1.0f, 0.3f, 1.0f});
}

void GameLoop::poll_events() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        switch (event.type) {
            case SDL_EVENT_QUIT:
                running_ = false;
                break;
            case SDL_EVENT_WINDOW_RESIZED: {
                int w = event.window.data1;
                int h = event.window.data2;
                glViewport(0, 0, w, h);
                renderer_.set_window_size(w, h);
                break;
            }
            default:
                input_manager_.process_event(event);
                break;
        }
    }
}

} // namespace mnt
