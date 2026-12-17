#ifndef SHADER_H
#define SHADER_H

#include <cstddef>
#include "glad/glad.h"

struct Vertex_Attribute {
    GLuint index;
    const char *name;
};

struct Shader {
    GLuint handle, vs_shader, fs_shader;
};

Shader create_shader(const char *vs_path, const char *fs_path, size_t n, Vertex_Attribute attributes[]);
void shader_destroy(Shader shader);

#endif // SHADER_H
