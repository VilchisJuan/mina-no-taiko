#pragma once

#include <glm/glm.hpp>
#include <string>
#include <functional>

namespace mnt {

class Renderer;
class TextRenderer;
class InputManager;

struct ButtonStyle {
    glm::vec4 normal_color   {0.23f, 0.23f, 0.36f, 1.0f};
    glm::vec4 hovered_color  {0.35f, 0.35f, 0.55f, 1.0f};
    glm::vec4 selected_color {0.90f, 0.49f, 0.13f, 1.0f};
    glm::vec4 text_color     {1.0f, 1.0f, 1.0f, 1.0f};
    float text_scale = 3.0f;
    float corner_radius = 0.0f;
};

class Button {
public:
    Button() = default;
    Button(std::string label, glm::vec2 pos, glm::vec2 size,
           ButtonStyle style, std::function<void()> on_click);

    void update(const InputManager& input);
    void render(Renderer& renderer, TextRenderer& text) const;

    void set_position(glm::vec2 pos) { position_ = pos; }
    void set_size(glm::vec2 size) { size_ = size; }
    void set_selected(bool selected) { selected_ = selected; }
    void set_label(const std::string& label) { label_ = label; }
    void set_style(const ButtonStyle& style) { style_ = style; }
    void set_on_click(std::function<void()> cb) { on_click_ = std::move(cb); }

    void activate();
    bool is_hovered() const { return hovered_; }
    bool contains_point(glm::vec2 point) const;
    const std::string& label() const { return label_; }

private:
    std::string label_;
    glm::vec2 position_{};
    glm::vec2 size_{};
    ButtonStyle style_;
    std::function<void()> on_click_;
    bool hovered_ = false;
    bool selected_ = false;
};

} // namespace mnt
