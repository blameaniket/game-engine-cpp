#include "shader.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>

static char *read_entire_file(const char *path) {
    FILE *f = std::fopen(path, "rb");
    if (!f) {
        std::fprintf(stderr, "[ERROR] Failed to open shader file: %s\n", path);
        return nullptr;
    }

    if (std::fseek(f, 0, SEEK_END) != 0) {
        std::fclose(f);
        return nullptr;
    }

    long size = std::ftell(f);
    if (size < 0) {
        std::fclose(f);
        return nullptr;
    }
    std::rewind(f);

    char *buffer = static_cast<char *>(std::malloc(static_cast<size_t>(size) + 1));
    if (!buffer) {
        std::fclose(f);
        return nullptr;
    }

    size_t read_bytes = std::fread(buffer, 1, static_cast<size_t>(size), f);
    buffer[read_bytes] = '\0';
    std::fclose(f);
    return buffer;
}

static GLuint compile_stage(const char *path, GLenum type) {
    char *source = read_entire_file(path);
    if (!source) return 0;

    GLuint shader = glCreateShader(type);
    const char *src_cstr = source;
    glShaderSource(shader, 1, &src_cstr, nullptr);
    glCompileShader(shader);
    std::free(source);

    GLint compiled = 0;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &compiled);
    if (!compiled) {
        GLint log_len = 0;
        glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &log_len);
        if (log_len > 0) {
            char *log = static_cast<char *>(std::malloc(static_cast<size_t>(log_len)));
            if (log) {
                glGetShaderInfoLog(shader, log_len, nullptr, log);
                std::fprintf(stderr, "[ERROR] Shader compile failed (%s):\n%s\n", path, log);
                std::free(log);
            }
        }
        glDeleteShader(shader);
        return 0;
    }

    return shader;
}

Shader create_shader(const char *vs_path, const char *fs_path, size_t n, Vertex_Attribute attributes[]) {
    Shader shader {};
    shader.vs_shader = compile_stage(vs_path, GL_VERTEX_SHADER);
    shader.fs_shader = compile_stage(fs_path, GL_FRAGMENT_SHADER);
    if (!shader.vs_shader || !shader.fs_shader) {
        shader_destroy(shader);
        return {};
    }

    shader.handle = glCreateProgram();
    glAttachShader(shader.handle, shader.vs_shader);
    glAttachShader(shader.handle, shader.fs_shader);

    for (size_t i = 0; i < n; i++) {
        if (attributes[i].name) {
            glBindAttribLocation(shader.handle, attributes[i].index, attributes[i].name);
        }
    }

    glLinkProgram(shader.handle);

    GLint linked = 0;
    glGetProgramiv(shader.handle, GL_LINK_STATUS, &linked);
    if (!linked) {
        GLint log_len = 0;
        glGetProgramiv(shader.handle, GL_INFO_LOG_LENGTH, &log_len);
        if (log_len > 0) {
            char *log = static_cast<char *>(std::malloc(static_cast<size_t>(log_len)));
            if (log) {
                glGetProgramInfoLog(shader.handle, log_len, nullptr, log);
                std::fprintf(stderr, "[ERROR] Shader link failed (%s, %s):\n%s\n", vs_path, fs_path, log);
                std::free(log);
            }
        }
        shader_destroy(shader);
        return {};
    }

    return shader;
}

void shader_destroy(Shader shader) {
    if (shader.handle) {
        if (shader.vs_shader) glDetachShader(shader.handle, shader.vs_shader);
        if (shader.fs_shader) glDetachShader(shader.handle, shader.fs_shader);
        glDeleteProgram(shader.handle);
    }
    if (shader.vs_shader) glDeleteShader(shader.vs_shader);
    if (shader.fs_shader) glDeleteShader(shader.handle);
}
