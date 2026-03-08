#pragma once

#include <glm/glm.hpp>
#include <SDL3/SDL.h>
#include <unordered_set>
#include <cstdint>

namespace mnt {

class InputManager {
public:
    void begin_frame();
    void process_event(const SDL_Event& event);

    bool is_key_pressed(SDL_Scancode key) const;
    bool is_key_held(SDL_Scancode key) const;

    glm::vec2 mouse_position() const { return mouse_pos_; }
    bool is_mouse_clicked() const { return mouse_clicked_; }
    glm::vec2 mouse_click_position() const { return mouse_click_pos_; }

private:
    std::unordered_set<SDL_Scancode> pressed_this_frame_;
    std::unordered_set<SDL_Scancode> held_keys_;
    glm::vec2 mouse_pos_{};
    bool mouse_clicked_ = false;
    glm::vec2 mouse_click_pos_{};
};

} // namespace mnt
