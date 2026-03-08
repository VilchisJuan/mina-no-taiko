#pragma once

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <string>

namespace mnt {

class Shader {
public:
    bool init(const char* vertex_src, const char* fragment_src);
    void shutdown();

    void bind() const;
    void set_mat4(const char* name, const glm::mat4& value) const;
    void set_int(const char* name, int value) const;

    GLuint id() const { return program_; }

private:
    GLuint program_ = 0;

    static GLuint compile(GLenum type, const char* source);
};

} // namespace mnt
