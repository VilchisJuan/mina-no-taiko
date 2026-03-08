#pragma once

#include <memory>
#include <unordered_map>

namespace mnt {

class Renderer;
class TextRenderer;
class InputManager;

enum class StateId {
    Loading,
    Menu,
    SongSelect,
    Gameplay,
    Results
};

class StateMachine;

class State {
public:
    virtual ~State() = default;

    virtual void on_enter() {}
    virtual void on_exit() {}
    virtual void handle_input(const InputManager& input) = 0;
    virtual void update(int64_t dt_us) = 0;
    virtual void render(Renderer& renderer, TextRenderer& text) = 0;

protected:
    StateMachine* state_machine_ = nullptr;
    friend class StateMachine;
};

class StateMachine {
public:
    void register_state(StateId id, std::unique_ptr<State> state);
    void transition_to(StateId id);

    void handle_input(const InputManager& input);
    void update(int64_t dt_us);
    void render(Renderer& renderer, TextRenderer& text);

    void request_quit() { quit_requested_ = true; }
    bool should_quit() const { return quit_requested_; }

private:
    std::unordered_map<StateId, std::unique_ptr<State>> states_;
    State* current_ = nullptr;
    bool quit_requested_ = false;
};

} // namespace mnt
