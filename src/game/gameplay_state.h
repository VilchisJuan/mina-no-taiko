#pragma once

#include "scene/scene.h"
#include "scene/elements/note.h"
#include "scene/elements/hit_zone.h"
#include <memory>
#include <vector>
#include <random>

namespace mnt {

/// Gameplay scene: track with notes travelling right-to-left toward a hit zone.
/// Notes are randomly spawned and can be hit with X (red) or C (blue).
/// Press Escape to return to the menu.
class GameplayState : public Scene {
public:
    void on_enter() override;
    void on_exit() override;
    void handle_input(const InputManager& input) override;
    void update(int64_t dt_us) override;
    void render(Renderer& renderer, TextRenderer& text) override;

private:
    void setup(int window_w, int window_h);
    void spawn_note();
    void try_hit(NoteType type);
    void remove_offscreen_notes();

    bool initialized_ = false;
    int last_w_ = 0;
    int last_h_ = 0;
    float scale_ = 1.0f;

    // Layout values (computed from window size)
    float track_y_ = 0.0f;
    float track_height_ = 0.0f;
    float hit_zone_x_ = 0.0f;
    float hit_zone_y_ = 0.0f;
    float hit_zone_radius_ = 0.0f;
    float note_radius_ = 0.0f;
    float note_speed_ = 0.0f;
    float spawn_x_ = 0.0f;

    // Note spawning
    int64_t spawn_timer_ = 0;
    int64_t spawn_interval_ = 700'000; // 700ms between notes
    std::mt19937 rng_{42};

    // Active notes (managed separately from Scene elements for fast iteration)
    std::vector<std::unique_ptr<Note>> notes_;

    // Score tracking
    int hits_ = 0;
    int misses_ = 0;
};

} // namespace mnt
