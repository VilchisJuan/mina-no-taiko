#include "input/input_manager.h"

namespace mnt {

void InputManager::begin_frame() {
    pressed_this_frame_.clear();
    mouse_clicked_ = false;
}

void InputManager::process_event(const SDL_Event& event) {
    switch (event.type) {
        case SDL_EVENT_KEY_DOWN:
            if (!event.key.repeat) {
                pressed_this_frame_.insert(event.key.scancode);
                held_keys_.insert(event.key.scancode);
            }
            break;
        case SDL_EVENT_KEY_UP:
            held_keys_.erase(event.key.scancode);
            break;
        case SDL_EVENT_MOUSE_MOTION:
            mouse_pos_ = {event.motion.x, event.motion.y};
            break;
        case SDL_EVENT_MOUSE_BUTTON_DOWN:
            if (event.button.button == SDL_BUTTON_LEFT) {
                mouse_clicked_ = true;
                mouse_click_pos_ = {event.button.x, event.button.y};
            }
            break;
        default:
            break;
    }
}

bool InputManager::is_key_pressed(SDL_Scancode key) const {
    return pressed_this_frame_.contains(key);
}

bool InputManager::is_key_held(SDL_Scancode key) const {
    return held_keys_.contains(key);
}

} // namespace mnt
