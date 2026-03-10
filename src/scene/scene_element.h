#pragma once

#include <glm/glm.hpp>
#include <cstdint>

namespace mnt {

class Renderer;
class TextRenderer;
class InputManager;

/// Base class for all scene elements. Elements are reusable, configurable
/// building blocks that can be loaded into any Scene.
class SceneElement {
public:
    virtual ~SceneElement() = default;

    virtual void on_enter() {}
    virtual void on_exit() {}
    virtual void handle_input(const InputManager& /*input*/) {}
    virtual void update(int64_t /*dt_us*/) {}
    virtual void render(Renderer& /*renderer*/, TextRenderer& /*text*/) {}

    void set_position(glm::vec2 pos) { position_ = pos; }
    void set_size(glm::vec2 size) { size_ = size; }
    void set_visible(bool v) { visible_ = v; }

    glm::vec2 position() const { return position_; }
    glm::vec2 size() const { return size_; }
    bool visible() const { return visible_; }

protected:
    glm::vec2 position_{0.0f};
    glm::vec2 size_{0.0f};
    bool visible_ = true;
};

} // namespace mnt
