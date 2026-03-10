#include "scene/elements/hit_zone.h"
#include "rendering/renderer.h"
#include <cmath>

namespace mnt {

HitZone::HitZone(const HitZoneConfig& config)
    : config_(config) {
    size_ = {config.radius * 2.0f, config.radius * 2.0f};
}

void HitZone::render(Renderer& renderer, TextRenderer& /*text*/) {
    renderer.draw_circle_outline(position_, config_.radius,
                                 config_.border_width, config_.color);
}

bool HitZone::is_x_inside(float x) const {
    return std::abs(x - position_.x) <= config_.radius;
}

void HitZone::set_config(const HitZoneConfig& config) {
    config_ = config;
    size_ = {config.radius * 2.0f, config.radius * 2.0f};
}

} // namespace mnt
