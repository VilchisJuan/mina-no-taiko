#pragma once

#include "core/state_machine.h"
#include "scene/scene_element.h"
#include <memory>
#include <string>
#include <vector>

namespace mnt {

/// A Scene is a State that manages a dynamic collection of SceneElements.
/// Subclass Scene to build specific game screens (gameplay, results, etc.)
/// and add/remove elements at runtime.
class Scene : public State {
public:
    void add_element(const std::string& name, std::unique_ptr<SceneElement> element);
    void remove_element(const std::string& name);
    SceneElement* get_element(const std::string& name);
    void clear_elements();

    void on_enter() override;
    void on_exit() override;
    void handle_input(const InputManager& input) override;
    void update(int64_t dt_us) override;
    void render(Renderer& renderer, TextRenderer& text) override;

private:
    struct ElementEntry {
        std::string name;
        std::unique_ptr<SceneElement> element;
    };
    std::vector<ElementEntry> elements_;
};

} // namespace mnt
