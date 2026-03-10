#include "game/gameplay_state.h"
#include "scene/elements/track.h"
#include "rendering/renderer.h"
#include "rendering/text_renderer.h"
#include "input/input_manager.h"
#include <algorithm>
#include <cstdio>

namespace mnt {

void GameplayState::on_enter() {
    initialized_ = false;
    notes_.clear();
    spawn_timer_ = 0;
    hits_ = 0;
    misses_ = 0;
    rng_.seed(42);
}

void GameplayState::on_exit() {
    clear_elements();
    notes_.clear();
}

void GameplayState::setup(int window_w, int window_h) {
    clear_elements();
    notes_.clear();
    spawn_timer_ = 0;

    float w = static_cast<float>(window_w);
    float h = static_cast<float>(window_h);
    scale_ = std::min(w / 1920.0f, h / 1080.0f);

    // --- Track layout ---
    // Track sits in the middle-upper area of the screen
    track_height_ = 120.0f * scale_;
    track_y_ = h * 0.42f - track_height_ * 0.5f;
    float track_x = 60.0f * scale_;
    float track_w = w - 120.0f * scale_;

    TrackConfig track_cfg;
    track_cfg.position = {track_x, track_y_};
    track_cfg.size = {track_w, track_height_};
    track_cfg.color = {0.15f, 0.15f, 0.25f, 1.0f};
    track_cfg.corner_radius = 16.0f * scale_;
    add_element("track", std::make_unique<Track>(track_cfg));

    // --- Hit zone ---
    hit_zone_radius_ = 50.0f * scale_;
    hit_zone_x_ = track_x + 140.0f * scale_;
    hit_zone_y_ = track_y_ + track_height_ * 0.5f;

    HitZoneConfig hz_cfg;
    hz_cfg.radius = hit_zone_radius_;
    hz_cfg.border_width = 4.0f * scale_;
    hz_cfg.color = {1.0f, 1.0f, 1.0f, 0.6f};

    auto hit_zone = std::make_unique<HitZone>(hz_cfg);
    hit_zone->set_position({hit_zone_x_, hit_zone_y_});
    add_element("hit_zone", std::move(hit_zone));

    // --- Note parameters ---
    note_radius_ = 35.0f * scale_;
    note_speed_ = 550.0f * scale_;
    spawn_x_ = track_x + track_w + note_radius_;

    last_w_ = window_w;
    last_h_ = window_h;
    initialized_ = true;
}

void GameplayState::spawn_note() {
    std::uniform_int_distribution<int> dist(0, 1);
    bool is_blue = dist(rng_) == 1;

    NoteConfig cfg;
    cfg.radius = note_radius_;
    cfg.speed = note_speed_;

    if (is_blue) {
        cfg.type = NoteType::Blue;
        cfg.color = {0.30f, 0.55f, 0.95f, 1.0f}; // blue
    } else {
        cfg.type = NoteType::Red;
        cfg.color = {0.95f, 0.30f, 0.30f, 1.0f}; // red
    }

    auto note = std::make_unique<Note>(cfg);
    note->set_position({spawn_x_, hit_zone_y_});
    notes_.push_back(std::move(note));
}

void GameplayState::try_hit(NoteType type) {
    // Find the closest active note of the matching type inside the hit zone
    Note* best = nullptr;
    float best_dist = 999999.0f;

    for (auto& note : notes_) {
        if (!note->is_active()) continue;
        if (note->type() != type) continue;

        float dist = std::abs(note->center_x() - hit_zone_x_);
        if (dist <= hit_zone_radius_ && dist < best_dist) {
            best = note.get();
            best_dist = dist;
        }
    }

    if (best) {
        best->deactivate();
        ++hits_;
    }
}

void GameplayState::remove_offscreen_notes() {
    for (auto& note : notes_) {
        if (note->is_active() && note->center_x() + note->radius() < 0.0f) {
            note->deactivate();
            ++misses_;
        }
    }

    // Erase deactivated notes
    notes_.erase(
        std::remove_if(notes_.begin(), notes_.end(),
                       [](const std::unique_ptr<Note>& n) { return !n->is_active(); }),
        notes_.end());
}

void GameplayState::handle_input(const InputManager& input) {
    if (input.is_key_pressed(SDL_SCANCODE_ESCAPE)) {
        state_machine_->transition_to(StateId::Menu);
        return;
    }

    // X key = red notes, C key = blue notes
    if (input.is_key_pressed(SDL_SCANCODE_X)) {
        try_hit(NoteType::Red);
    }
    if (input.is_key_pressed(SDL_SCANCODE_C)) {
        try_hit(NoteType::Blue);
    }
}

void GameplayState::update(int64_t dt_us) {
    // Update scene elements (track, hit zone)
    Scene::update(dt_us);

    // Update active notes
    for (auto& note : notes_) {
        note->update(dt_us);
    }

    // Spawn new notes on a timer
    spawn_timer_ += dt_us;
    if (spawn_timer_ >= spawn_interval_) {
        spawn_timer_ -= spawn_interval_;
        spawn_note();
    }

    remove_offscreen_notes();
}

void GameplayState::render(Renderer& renderer, TextRenderer& text) {
    int w = renderer.window_width();
    int h = renderer.window_height();

    // Re-setup if window resized or not yet initialized
    if (!initialized_ || w != last_w_ || h != last_h_) {
        setup(w, h);
    }

    // Render scene elements (track, hit zone)
    Scene::render(renderer, text);

    // Render active notes
    for (auto& note : notes_) {
        if (note->is_active()) {
            note->render(renderer, text);
        }
    }

    renderer.flush();

    // HUD: score display
    float hud_scale = 3.0f * scale_;
    glm::vec4 hud_color{1.0f, 1.0f, 1.0f, 1.0f};

    char score_buf[64];
    std::snprintf(score_buf, sizeof(score_buf), "HITS: %d  MISS: %d", hits_, misses_);
    float score_w = text.measure_width(score_buf, hud_scale);
    float score_x = (static_cast<float>(w) - score_w) * 0.5f;
    float score_y = static_cast<float>(h) * 0.08f;
    text.draw_text(renderer, score_buf, {score_x, score_y}, hud_scale, hud_color);

    // Key hint at bottom
    float hint_scale = 2.0f * scale_;
    glm::vec4 hint_color{0.6f, 0.6f, 0.7f, 1.0f};
    const char* hint = "X = RED   C = BLUE   ESC = BACK";
    float hint_w = text.measure_width(hint, hint_scale);
    float hint_x = (static_cast<float>(w) - hint_w) * 0.5f;
    float hint_y = static_cast<float>(h) * 0.90f;
    text.draw_text(renderer, hint, {hint_x, hint_y}, hint_scale, hint_color);
}

} // namespace mnt
