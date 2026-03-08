#include "ui/button.h"
#include "rendering/renderer.h"
#include "rendering/text_renderer.h"
#include "input/input_manager.h"

namespace mnt {

Button::Button(std::string label, glm::vec2 pos, glm::vec2 size,
               ButtonStyle style, std::function<void()> on_click)
    : label_(std::move(label))
    , position_(pos)
    , size_(size)
    , style_(style)
    , on_click_(std::move(on_click)) {}

bool Button::contains_point(glm::vec2 point) const {
    return point.x >= position_.x && point.x <= position_.x + size_.x &&
           point.y >= position_.y && point.y <= position_.y + size_.y;
}

void Button::activate() {
    if (on_click_) on_click_();
}

void Button::update(const InputManager& input) {
    hovered_ = contains_point(input.mouse_position());
}

void Button::render(Renderer& renderer, TextRenderer& text) const {
    glm::vec4 bg_color = style_.normal_color;
    if (selected_) {
        bg_color = style_.selected_color;
    } else if (hovered_) {
        bg_color = style_.hovered_color;
    }

    renderer.draw_quad(position_, size_, bg_color, style_.corner_radius);

    float text_w = text.measure_width(label_, style_.text_scale);
    float text_h = TextRenderer::GLYPH_H * style_.text_scale;
    float text_x = position_.x + (size_.x - text_w) * 0.5f;
    float text_y = position_.y + (size_.y - text_h) * 0.5f;

    // Flush colored quads before switching to text texture
    renderer.flush();
    text.draw_text(renderer, label_, {text_x, text_y}, style_.text_scale, style_.text_color);
    renderer.flush();
}

} // namespace mnt
