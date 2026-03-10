#include "rendering/renderer.h"
#include <glm/gtc/matrix_transform.hpp>

namespace mnt {

static const char* VERTEX_SRC = R"(
#version 330 core
layout(location = 0) in vec2 a_position;
layout(location = 1) in vec4 a_color;
layout(location = 2) in vec2 a_texcoord;
layout(location = 3) in vec2 a_local_pos;
layout(location = 4) in vec2 a_quad_size;
layout(location = 5) in float a_corner_radius;
layout(location = 6) in float a_border_width;

uniform mat4 u_projection;

out vec4 v_color;
out vec2 v_texcoord;
out vec2 v_local_pos;
out vec2 v_quad_size;
out float v_corner_radius;
out float v_border_width;

void main() {
    gl_Position = u_projection * vec4(a_position, 0.0, 1.0);
    v_color = a_color;
    v_texcoord = a_texcoord;
    v_local_pos = a_local_pos;
    v_quad_size = a_quad_size;
    v_corner_radius = a_corner_radius;
    v_border_width = a_border_width;
}
)";

static const char* FRAGMENT_SRC = R"(
#version 330 core
in vec4 v_color;
in vec2 v_texcoord;
in vec2 v_local_pos;
in vec2 v_quad_size;
in float v_corner_radius;
in float v_border_width;

uniform sampler2D u_texture;

out vec4 frag_color;

float rounded_box_sdf(vec2 p, vec2 half_size, float radius) {
    vec2 q = abs(p) - half_size + radius;
    return min(max(q.x, q.y), 0.0) + length(max(q, 0.0)) - radius;
}

void main() {
    vec4 base = v_color * texture(u_texture, v_texcoord);

    if (v_corner_radius > 0.0 && v_quad_size.x > 0.0) {
        vec2 pixel_pos = v_local_pos * v_quad_size - v_quad_size * 0.5;
        float dist = rounded_box_sdf(pixel_pos, v_quad_size * 0.5, v_corner_radius);
        float aa = smoothstep(1.0, -1.0, dist);
        base.a *= aa;

        // Border-only mode: discard pixels too far inside the shape
        if (v_border_width > 0.0) {
            float inner_aa = smoothstep(-1.0, 1.0, dist + v_border_width);
            base.a *= inner_aa;
        }
    }

    frag_color = base;
}
)";

bool Renderer::init(int width, int height) {
    window_width_ = width;
    window_height_ = height;

    if (!shader_.init(VERTEX_SRC, FRAGMENT_SRC)) {
        return false;
    }

    glGenVertexArrays(1, &vao_);
    glGenBuffers(1, &vbo_);
    glGenBuffers(1, &ebo_);

    glBindVertexArray(vao_);

    glBindBuffer(GL_ARRAY_BUFFER, vbo_);
    glBufferData(GL_ARRAY_BUFFER, MAX_VERTICES * sizeof(Vertex), nullptr, GL_DYNAMIC_DRAW);

    // position
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex),
                          (void*)offsetof(Vertex, position));
    glEnableVertexAttribArray(0);

    // color
    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, sizeof(Vertex),
                          (void*)offsetof(Vertex, color));
    glEnableVertexAttribArray(1);

    // texcoord
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex),
                          (void*)offsetof(Vertex, texcoord));
    glEnableVertexAttribArray(2);

    // local_pos
    glVertexAttribPointer(3, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex),
                          (void*)offsetof(Vertex, local_pos));
    glEnableVertexAttribArray(3);

    // quad_size
    glVertexAttribPointer(4, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex),
                          (void*)offsetof(Vertex, quad_size));
    glEnableVertexAttribArray(4);

    // corner_radius
    glVertexAttribPointer(5, 1, GL_FLOAT, GL_FALSE, sizeof(Vertex),
                          (void*)offsetof(Vertex, corner_radius));
    glEnableVertexAttribArray(5);

    // border_width
    glVertexAttribPointer(6, 1, GL_FLOAT, GL_FALSE, sizeof(Vertex),
                          (void*)offsetof(Vertex, border_width));
    glEnableVertexAttribArray(6);

    // Pre-generate index buffer
    std::vector<uint32_t> indices(MAX_INDICES);
    for (int i = 0; i < MAX_QUADS; i++) {
        uint32_t base = i * 4;
        indices[i * 6 + 0] = base + 0;
        indices[i * 6 + 1] = base + 1;
        indices[i * 6 + 2] = base + 2;
        indices[i * 6 + 3] = base + 2;
        indices[i * 6 + 4] = base + 3;
        indices[i * 6 + 5] = base + 0;
    }
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo_);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(uint32_t),
                 indices.data(), GL_STATIC_DRAW);

    glBindVertexArray(0);

    // 1x1 white texture for colored quads
    uint32_t white_pixel = 0xFFFFFFFF;
    glGenTextures(1, &white_texture_);
    glBindTexture(GL_TEXTURE_2D, white_texture_);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, 1, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE, &white_pixel);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glBindTexture(GL_TEXTURE_2D, 0);

    current_texture_ = white_texture_;
    vertices_.reserve(MAX_VERTICES);

    update_projection();

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    return true;
}

void Renderer::shutdown() {
    if (white_texture_) { glDeleteTextures(1, &white_texture_); white_texture_ = 0; }
    if (ebo_) { glDeleteBuffers(1, &ebo_); ebo_ = 0; }
    if (vbo_) { glDeleteBuffers(1, &vbo_); vbo_ = 0; }
    if (vao_) { glDeleteVertexArrays(1, &vao_); vao_ = 0; }
    shader_.shutdown();
}

void Renderer::begin_frame() {
    glClearColor(0.1f, 0.1f, 0.18f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    shader_.bind();
    shader_.set_mat4("u_projection", projection_);
    shader_.set_int("u_texture", 0);

    glActiveTexture(GL_TEXTURE0);
    current_texture_ = white_texture_;
    glBindTexture(GL_TEXTURE_2D, current_texture_);

    vertices_.clear();
}

void Renderer::end_frame() {
    flush();
}

void Renderer::draw_quad(glm::vec2 pos, glm::vec2 size, glm::vec4 color,
                         float corner_radius, float border_width) {
    if (white_texture_ != current_texture_) {
        flush();
        bind_texture(white_texture_);
    }

    if (static_cast<int>(vertices_.size()) + 4 > MAX_VERTICES) {
        flush();
    }

    float x0 = pos.x, y0 = pos.y;
    float x1 = pos.x + size.x, y1 = pos.y + size.y;

    vertices_.push_back({{x0, y0}, color, {0, 0}, {0, 0}, size, corner_radius, border_width});
    vertices_.push_back({{x1, y0}, color, {1, 0}, {1, 0}, size, corner_radius, border_width});
    vertices_.push_back({{x1, y1}, color, {1, 1}, {1, 1}, size, corner_radius, border_width});
    vertices_.push_back({{x0, y1}, color, {0, 1}, {0, 1}, size, corner_radius, border_width});
}

void Renderer::draw_textured_quad(GLuint texture, glm::vec2 pos, glm::vec2 size,
                                  glm::vec4 color, glm::vec2 uv_min, glm::vec2 uv_max) {
    if (texture != current_texture_) {
        flush();
        bind_texture(texture);
    }

    if (static_cast<int>(vertices_.size()) + 4 > MAX_VERTICES) {
        flush();
    }

    float x0 = pos.x, y0 = pos.y;
    float x1 = pos.x + size.x, y1 = pos.y + size.y;

    // No SDF for textured quads: corner_radius = 0, quad_size = {0,0}
    vertices_.push_back({{x0, y0}, color, {uv_min.x, uv_min.y}, {0,0}, {0,0}, 0.0f, 0.0f});
    vertices_.push_back({{x1, y0}, color, {uv_max.x, uv_min.y}, {0,0}, {0,0}, 0.0f, 0.0f});
    vertices_.push_back({{x1, y1}, color, {uv_max.x, uv_max.y}, {0,0}, {0,0}, 0.0f, 0.0f});
    vertices_.push_back({{x0, y1}, color, {uv_min.x, uv_max.y}, {0,0}, {0,0}, 0.0f, 0.0f});
}

void Renderer::draw_circle(glm::vec2 center, float radius, glm::vec4 color) {
    glm::vec2 pos = center - glm::vec2(radius);
    glm::vec2 size{radius * 2.0f, radius * 2.0f};
    draw_quad(pos, size, color, radius, 0.0f);
}

void Renderer::draw_circle_outline(glm::vec2 center, float radius,
                                   float border_width, glm::vec4 color) {
    glm::vec2 pos = center - glm::vec2(radius);
    glm::vec2 size{radius * 2.0f, radius * 2.0f};
    draw_quad(pos, size, color, radius, border_width);
}

void Renderer::flush() {
    if (vertices_.empty()) return;

    glBindVertexArray(vao_);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_);
    glBufferSubData(GL_ARRAY_BUFFER, 0, vertices_.size() * sizeof(Vertex), vertices_.data());

    int quad_count = static_cast<int>(vertices_.size()) / 4;
    glDrawElements(GL_TRIANGLES, quad_count * 6, GL_UNSIGNED_INT, nullptr);

    vertices_.clear();
}

void Renderer::bind_texture(GLuint texture) {
    current_texture_ = texture;
    glBindTexture(GL_TEXTURE_2D, current_texture_);
}

void Renderer::set_window_size(int w, int h) {
    window_width_ = w;
    window_height_ = h;
    update_projection();
}

void Renderer::update_projection() {
    projection_ = glm::ortho(0.0f, static_cast<float>(window_width_),
                              static_cast<float>(window_height_), 0.0f,
                              -1.0f, 1.0f);
}

} // namespace mnt
