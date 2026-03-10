#pragma once

#include "scene/scene_element.h"
#include <glm/glm.hpp>

namespace mnt {

/// Configuration for the hit registration zone.
struct HitZoneConfig {
    float radius = 45.0f;
    float border_width = 4.0f;
    glm::vec4 color{1.0f, 1.0f, 1.0f, 0.7f};
};

/// A border-only circle that marks the note registration zone.
/// Notes inside this zone can be hit. Reusable across any scene.
class HitZone : public SceneElement {
public:
    explicit HitZone(const HitZoneConfig& config);

    void render(Renderer& renderer, TextRenderer& text) override;

    float radius() const { return config_.radius; }
    float center_x() const { return position_.x; }
    float center_y() const { return position_.y; }

    /// Returns true if a point at the given x position is within the zone.
    bool is_x_inside(float x) const;

    void set_config(const HitZoneConfig& config);

private:
    HitZoneConfig config_;
};

} // namespace mnt
