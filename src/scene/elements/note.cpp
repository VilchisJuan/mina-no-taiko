#include "scene/elements/note.h"
#include "rendering/renderer.h"

namespace mnt {

Note::Note(const NoteConfig& config)
    : config_(config) {
    // size_ stores diameter for reference
    size_ = {config.radius * 2.0f, config.radius * 2.0f};
}

void Note::update(int64_t dt_us) {
    if (!active_) return;

    // Move left (negative x direction) at configured speed
    float dt_sec = static_cast<float>(dt_us) / 1'000'000.0f;
    position_.x -= config_.speed * dt_sec;
}

void Note::render(Renderer& renderer, TextRenderer& /*text*/) {
    if (!active_ || !visible_) return;
    renderer.draw_circle(position_, config_.radius, config_.color);
}

void Note::deactivate() {
    active_ = false;
    visible_ = false;
}

} // namespace mnt
