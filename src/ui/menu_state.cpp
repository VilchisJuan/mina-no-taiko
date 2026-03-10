#include "ui/menu_state.h"
#include "rendering/renderer.h"
#include "rendering/text_renderer.h"
#include "input/input_manager.h"
#include <algorithm>
#include <cmath>

namespace mnt {

void MenuState::init_carousel(int window_w, int window_h) {
    float w = static_cast<float>(window_w);
    float h = static_cast<float>(window_h);

    // Reference design resolution: 1920x1080
    float scale = std::min(w / 1920.0f, h / 1080.0f);

    CarouselConfig config;
    config.center = {w * 0.5f, h * 0.55f};
    config.button_size = {320.0f * scale, 60.0f * scale};
    config.vertical_spacing = 85.0f * scale;
    config.horizontal_shift = 45.0f * scale;
    config.scale_falloff = 0.13f;
    config.alpha_falloff = 0.25f;
    config.corner_radius = 20.0f * scale;
    config.max_visible = 5;
    config.scroll_speed = 12.0f;

    config.button_style.selected_color = {0.90f, 0.49f, 0.13f, 1.0f};
    config.button_style.normal_color   = {0.23f, 0.23f, 0.36f, 1.0f};
    config.button_style.text_color     = {1.0f, 1.0f, 1.0f, 1.0f};
    config.button_style.text_scale     = 3.0f * scale;

    carousel_ = Carousel(config);

    carousel_.add_item("Play", [this]() {
        state_machine_->transition_to(StateId::Gameplay);
    });
    carousel_.add_item("Song Select", [this]() {
        // TODO: transition to song select
    });
    carousel_.add_item("Settings", [this]() {
        // TODO: transition to settings
    });
    carousel_.add_item("Calibration", [this]() {
        // TODO: transition to calibration
    });
    carousel_.add_item("Credits", [this]() {
        // TODO: transition to credits
    });
    carousel_.add_item("Exit", [this]() {
        state_machine_->request_quit();
    });

    last_window_w_ = window_w;
    last_window_h_ = window_h;
    initialized_ = true;
}

void MenuState::on_enter() {
    initialized_ = false;
}

void MenuState::on_exit() {}

void MenuState::handle_input(const InputManager& input) {
    if (input.is_key_pressed(SDL_SCANCODE_ESCAPE)) {
        state_machine_->request_quit();
        return;
    }

    carousel_.handle_input(input);
}

void MenuState::update(int64_t dt_us) {
    carousel_.update(dt_us);
}

void MenuState::render(Renderer& renderer, TextRenderer& text) {
    int w = renderer.window_width();
    int h = renderer.window_height();

    // Re-initialize if not yet done or window was resized
    if (!initialized_ || w != last_window_w_ || h != last_window_h_) {
        init_carousel(w, h);
    }

    // Reference design resolution: 1920x1080
    float scale = std::min(static_cast<float>(w) / 1920.0f,
                           static_cast<float>(h) / 1080.0f);

    // Title
    float title_scale = 4.0f * scale;
    const char* title = "MINA NO TAIKO";
    float title_w = text.measure_width(title, title_scale);
    float title_x = (w - title_w) * 0.5f;
    float title_y = static_cast<float>(h) * 0.07f;
    glm::vec4 title_color{0.95f, 0.77f, 0.06f, 1.0f};

    text.draw_text(renderer, title, {title_x, title_y}, title_scale, title_color);
    renderer.flush();

    // Carousel
    carousel_.render(renderer, text);
}

} // namespace mnt
