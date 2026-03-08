#include "rendering/shader.h"
#include <glm/gtc/type_ptr.hpp>
#include <SDL3/SDL.h>

namespace mnt {

GLuint Shader::compile(GLenum type, const char* source) {
    GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);

    GLint success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        char log[512];
        glGetShaderInfoLog(shader, sizeof(log), nullptr, log);
        SDL_Log("Shader compile error: %s", log);
        glDeleteShader(shader);
        return 0;
    }
    return shader;
}

bool Shader::init(const char* vertex_src, const char* fragment_src) {
    GLuint vert = compile(GL_VERTEX_SHADER, vertex_src);
    if (!vert) return false;

    GLuint frag = compile(GL_FRAGMENT_SHADER, fragment_src);
    if (!frag) {
        glDeleteShader(vert);
        return false;
    }

    program_ = glCreateProgram();
    glAttachShader(program_, vert);
    glAttachShader(program_, frag);
    glLinkProgram(program_);

    glDeleteShader(vert);
    glDeleteShader(frag);

    GLint success;
    glGetProgramiv(program_, GL_LINK_STATUS, &success);
    if (!success) {
        char log[512];
        glGetProgramInfoLog(program_, sizeof(log), nullptr, log);
        SDL_Log("Shader link error: %s", log);
        glDeleteProgram(program_);
        program_ = 0;
        return false;
    }
    return true;
}

void Shader::shutdown() {
    if (program_) {
        glDeleteProgram(program_);
        program_ = 0;
    }
}

void Shader::bind() const {
    glUseProgram(program_);
}

void Shader::set_mat4(const char* name, const glm::mat4& value) const {
    GLint loc = glGetUniformLocation(program_, name);
    glUniformMatrix4fv(loc, 1, GL_FALSE, glm::value_ptr(value));
}

void Shader::set_int(const char* name, int value) const {
    GLint loc = glGetUniformLocation(program_, name);
    glUniform1i(loc, value);
}

} // namespace mnt
