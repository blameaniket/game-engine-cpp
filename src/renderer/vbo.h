#ifndef VBO_H
#define VBO_H

#include <cstddef>
#include "glad/glad.h"

struct VBO {
    GLuint handle;
    GLint type;
    bool dynamic;
};

void vbo_init(VBO *vbo, GLint type, bool dynamic);
void vbo_bind(VBO *vbo);
void vbo_buffer(VBO *vbo, const void *data, size_t offset, size_t count);
void vbo_destroy(VBO *vbo);

#endif // VBO_H
