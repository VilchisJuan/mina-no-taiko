#pragma once

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <string_view>

namespace mnt {

class Renderer;

class TextRenderer {
public:
    bool init(Renderer& renderer);
    void shutdown();

    void draw_text(Renderer& renderer, std::string_view text,
                   glm::vec2 pos, float scale, glm::vec4 color);

    float measure_width(std::string_view text, float scale) const;

    static constexpr int GLYPH_W = 8;
    static constexpr int GLYPH_H = 8;

private:
    GLuint font_texture_ = 0;

    static constexpr int ATLAS_COLS = 16;
    static constexpr int ATLAS_ROWS = 6;
    static constexpr int ATLAS_W = ATLAS_COLS * GLYPH_W; // 128
    static constexpr int ATLAS_H = ATLAS_ROWS * GLYPH_H; // 48
    static constexpr int FIRST_CHAR = 32;
    static constexpr int LAST_CHAR = 126;
};

} // namespace mnt
