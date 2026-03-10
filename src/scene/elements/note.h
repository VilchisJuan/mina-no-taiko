#pragma once

#include "scene/scene_element.h"
#include <glm/glm.hpp>

namespace mnt {

/// Note types corresponding to different input keys.
enum class NoteType {
    Red,   // Hit with X key
    Blue   // Hit with C key
};

/// Configuration for a note circle element.
struct NoteConfig {
    float radius = 30.0f;
    glm::vec4 color{1.0f, 0.3f, 0.3f, 1.0f};
    NoteType type = NoteType::Red;
    float speed = 500.0f;  // pixels per second (at reference resolution)
};

/// A filled circle that travels along the track. Configurable color,
/// radius, speed, and note type. Reusable across any scene.
class Note : public SceneElement {
public:
    explicit Note(const NoteConfig& config);

    void update(int64_t dt_us) override;
    void render(Renderer& renderer, TextRenderer& text) override;

    NoteType type() const { return config_.type; }
    float radius() const { return config_.radius; }
    float center_x() const { return position_.x; }
    float center_y() const { return position_.y; }
    float speed() const { return config_.speed; }
    bool is_active() const { return active_; }

    void set_speed(float s) { config_.speed = s; }
    void deactivate();

private:
    NoteConfig config_;
    bool active_ = true;
};

} // namespace mnt
