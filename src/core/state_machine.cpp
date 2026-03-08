#include "core/state_machine.h"
#include "rendering/renderer.h"
#include "rendering/text_renderer.h"
#include "input/input_manager.h"

namespace mnt {

void StateMachine::register_state(StateId id, std::unique_ptr<State> state) {
    state->state_machine_ = this;
    states_[id] = std::move(state);
}

void StateMachine::transition_to(StateId id) {
    auto it = states_.find(id);
    if (it == states_.end()) return;

    if (current_) {
        current_->on_exit();
    }
    current_ = it->second.get();
    current_->on_enter();
}

void StateMachine::handle_input(const InputManager& input) {
    if (current_) current_->handle_input(input);
}

void StateMachine::update(int64_t dt_us) {
    if (current_) current_->update(dt_us);
}

void StateMachine::render(Renderer& renderer, TextRenderer& text) {
    if (current_) current_->render(renderer, text);
}

} // namespace mnt
