#pragma once

#include "scene/scene_element.h"
#include <glm/glm.hpp>

namespace mnt {

/// Configuration for the track lane element.
struct TrackConfig {
    glm::vec2 position{0.0f};
    glm::vec2 size{0.0f};
    glm::vec4 color{0.18f, 0.18f, 0.28f, 1.0f};
    float corner_radius = 0.0f;
};

/// A horizontal lane where notes travel. Configurable position, size,
/// color, and corner radius. Reusable across any scene.
class Track : public SceneElement {
public:
    explicit Track(const TrackConfig& config);

    void render(Renderer& renderer, TextRenderer& text) override;

    const TrackConfig& config() const { return config_; }
    void set_config(const TrackConfig& config);

private:
    TrackConfig config_;
};

} // namespace mnt
