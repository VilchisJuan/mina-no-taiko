#include "scene/elements/track.h"
#include "rendering/renderer.h"

namespace mnt {

Track::Track(const TrackConfig& config)
    : config_(config) {
    position_ = config.position;
    size_ = config.size;
}

void Track::render(Renderer& renderer, TextRenderer& /*text*/) {
    renderer.draw_quad(config_.position, config_.size,
                       config_.color, config_.corner_radius);
}

void Track::set_config(const TrackConfig& config) {
    config_ = config;
    position_ = config.position;
    size_ = config.size;
}

} // namespace mnt
