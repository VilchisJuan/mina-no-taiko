#pragma once

#include "rendering/shader.h"
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <vector>

namespace mnt {

class Renderer {
public:
    bool init(int width, int height);
    void shutdown();

    void begin_frame();
    void end_frame();

    void draw_quad(glm::vec2 pos, glm::vec2 size, glm::vec4 color,
                   float corner_radius = 0.0f, float border_width = 0.0f);
    void draw_textured_quad(GLuint texture, glm::vec2 pos, glm::vec2 size,
                            glm::vec4 color, glm::vec2 uv_min, glm::vec2 uv_max);
    void draw_circle(glm::vec2 center, float radius, glm::vec4 color);
    void draw_circle_outline(glm::vec2 center, float radius,
                             float border_width, glm::vec4 color);
    void flush();

    void set_window_size(int w, int h);
    int window_width() const { return window_width_; }
    int window_height() const { return window_height_; }

    GLuint white_texture() const { return white_texture_; }

private:
    struct Vertex {
        glm::vec2 position;
        glm::vec4 color;
        glm::vec2 texcoord;
        glm::vec2 local_pos;      // [0,1] position within quad (for SDF)
        glm::vec2 quad_size;      // pixel size of quad (0 = no SDF)
        float corner_radius;      // corner radius in pixels
        float border_width;       // >0 = outline only (ring), 0 = filled
    };

    void bind_texture(GLuint texture);
    void update_projection();

    Shader shader_;
    GLuint vao_ = 0;
    GLuint vbo_ = 0;
    GLuint ebo_ = 0;
    GLuint white_texture_ = 0;
    GLuint current_texture_ = 0;

    std::vector<Vertex> vertices_;

    int window_width_ = 0;
    int window_height_ = 0;
    glm::mat4 projection_{1.0f};

    static constexpr int MAX_QUADS = 1000;
    static constexpr int MAX_VERTICES = MAX_QUADS * 4;
    static constexpr int MAX_INDICES = MAX_QUADS * 6;
};

} // namespace mnt
