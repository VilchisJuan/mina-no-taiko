#include "ui/carousel.h"
#include "rendering/renderer.h"
#include "rendering/text_renderer.h"
#include "input/input_manager.h"
#include <algorithm>
#include <cmath>

namespace mnt {

Carousel::Carousel(CarouselConfig config)
    : config_(config) {}

void Carousel::add_item(const std::string& label, std::function<void()> on_click) {
    items_.push_back({label, std::move(on_click)});
}

float Carousel::wrap_offset(float offset, int count) const {
    float half = count * 0.5f;
    while (offset > half) offset -= count;
    while (offset < -half) offset += count;
    return offset;
}

void Carousel::handle_input(const InputManager& input) {
    int count = static_cast<int>(items_.size());
    if (count == 0) return;

    if (input.is_key_pressed(SDL_SCANCODE_UP)) {
        selected_index_ = (selected_index_ - 1 + count) % count;
    }
    if (input.is_key_pressed(SDL_SCANCODE_DOWN)) {
        selected_index_ = (selected_index_ + 1) % count;
    }
    if (input.is_key_pressed(SDL_SCANCODE_RETURN)) {
        if (items_[selected_index_].on_click) {
            items_[selected_index_].on_click();
        }
    }

    // Mouse click on center item activates it
    if (input.is_mouse_clicked()) {
        glm::vec2 click = input.mouse_click_position();
        glm::vec2 half = config_.button_size * 0.5f;
        glm::vec2 center_pos = config_.center - half;
        if (click.x >= center_pos.x && click.x <= center_pos.x + config_.button_size.x &&
            click.y >= center_pos.y && click.y <= center_pos.y + config_.button_size.y) {
            if (items_[selected_index_].on_click) {
                items_[selected_index_].on_click();
            }
        }
    }
}

void Carousel::update(int64_t dt_us) {
    int count = static_cast<int>(items_.size());
    if (count == 0) return;

    // Smooth scroll toward selected index
    float target = static_cast<float>(selected_index_);
    float diff = wrap_offset(target - scroll_offset_, count);

    float t = static_cast<float>(dt_us) / 1'000'000.0f;
    float decay = std::exp(-config_.scroll_speed * t);
    scroll_offset_ += diff * (1.0f - decay);

    // Keep in [0, count)
    while (scroll_offset_ < 0.0f) scroll_offset_ += count;
    while (scroll_offset_ >= count) scroll_offset_ -= count;
}

void Carousel::render(Renderer& renderer, TextRenderer& text) {
    int count = static_cast<int>(items_.size());
    if (count == 0) return;

    float max_vis = static_cast<float>(config_.max_visible) * 0.5f + 0.5f;

    // Build render list sorted by distance from center (back to front)
    struct RenderItem {
        int index;
        float offset;
        float abs_offset;
    };

    std::vector<RenderItem> render_list;
    render_list.reserve(count);

    for (int i = 0; i < count; i++) {
        float offset = wrap_offset(static_cast<float>(i) - scroll_offset_, count);
        float abs_off = std::abs(offset);
        if (abs_off < max_vis) {
            render_list.push_back({i, offset, abs_off});
        }
    }

    // Sort: farthest first (drawn behind)
    std::sort(render_list.begin(), render_list.end(),
              [](const RenderItem& a, const RenderItem& b) {
                  return a.abs_offset > b.abs_offset;
              });

    for (const auto& ri : render_list) {
        float d = ri.offset;
        float abs_d = ri.abs_offset;

        // Scale and alpha based on distance from center
        float scale = std::max(0.3f, 1.0f - abs_d * config_.scale_falloff);
        float alpha = std::max(0.1f, 1.0f - abs_d * config_.alpha_falloff);

        // Position: items shift left and up/down from center
        float x_shift = -abs_d * config_.horizontal_shift;
        float y_shift = d * config_.vertical_spacing;

        glm::vec2 btn_size = config_.button_size * scale;
        glm::vec2 btn_center = {
            config_.center.x + x_shift,
            config_.center.y + y_shift
        };
        glm::vec2 btn_pos = btn_center - btn_size * 0.5f;

        // Color
        bool is_selected = (abs_d < 0.1f);
        glm::vec4 bg_color = is_selected
            ? config_.button_style.selected_color
            : config_.button_style.normal_color;
        bg_color.a *= alpha;

        glm::vec4 txt_color = config_.button_style.text_color;
        txt_color.a *= alpha;

        float radius = config_.corner_radius * scale;
        float text_scale = config_.button_style.text_scale * scale;

        // Draw background
        renderer.draw_quad(btn_pos, btn_size, bg_color, radius);
        renderer.flush();

        // Draw label centered in button
        const auto& label = items_[ri.index].label;
        float text_w = text.measure_width(label, text_scale);
        float text_h = TextRenderer::GLYPH_H * text_scale;
        float text_x = btn_center.x - text_w * 0.5f;
        float text_y = btn_center.y - text_h * 0.5f;

        text.draw_text(renderer, label, {text_x, text_y}, text_scale, txt_color);
        renderer.flush();
    }
}

} // namespace mnt
