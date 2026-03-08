#pragma once

#include "ui/button.h"
#include <vector>
#include <string>
#include <functional>

namespace mnt {

class Renderer;
class TextRenderer;
class InputManager;

struct CarouselConfig {
    glm::vec2 center;                          // center of the ring
    glm::vec2 button_size{320.0f, 60.0f};      // size of the center (selected) button
    float vertical_spacing   = 85.0f;          // vertical distance between items
    float horizontal_shift   = 45.0f;          // how far items shift left per offset
    float scale_falloff      = 0.13f;          // scale reduction per offset unit
    float alpha_falloff      = 0.25f;          // alpha reduction per offset unit
    float corner_radius      = 20.0f;          // button corner radius
    int   max_visible        = 5;              // max items visible at once
    float scroll_speed       = 12.0f;          // exponential decay speed
    ButtonStyle button_style;
};

class Carousel {
public:
    explicit Carousel(CarouselConfig config = {});

    void add_item(const std::string& label, std::function<void()> on_click);
    void handle_input(const InputManager& input);
    void update(int64_t dt_us);
    void render(Renderer& renderer, TextRenderer& text);

    int selected_index() const { return selected_index_; }
    int item_count() const { return static_cast<int>(items_.size()); }

private:
    struct ItemData {
        std::string label;
        std::function<void()> on_click;
    };

    std::vector<ItemData> items_;
    int selected_index_ = 0;
    float scroll_offset_ = 0.0f;
    CarouselConfig config_;

    float wrap_offset(float offset, int count) const;
};

} // namespace mnt
