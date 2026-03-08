#pragma once

#include "core/state_machine.h"
#include "ui/carousel.h"

namespace mnt {

class MenuState : public State {
public:
    MenuState() = default;

    void on_enter() override;
    void on_exit() override;
    void handle_input(const InputManager& input) override;
    void update(int64_t dt_us) override;
    void render(Renderer& renderer, TextRenderer& text) override;

private:
    Carousel carousel_;
    bool initialized_ = false;
    int last_window_w_ = 0;
    int last_window_h_ = 0;

    void init_carousel(int window_w, int window_h);
};

} // namespace mnt
