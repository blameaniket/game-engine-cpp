#include <cstddef>
#include "glad/glad.h"

#include "vbo.h"

void vbo_init(VBO *vbo, GLint type, bool dynamic) {
    vbo->type = type;
    vbo->dynamic = dynamic;
    glGenBuffers(1, &vbo->handle);
}

void vbo_bind(VBO *vbo) {
    glBindBuffer(vbo->type, vbo->handle);
}

void vbo_buffer(VBO *vbo, const void *data, size_t offset, size_t count) {
    vbo_bind(vbo);
    glBufferData(vbo->type, count - offset, data, vbo->dynamic ? GL_DYNAMIC_DRAW : GL_STATIC_DRAW);
}

void vbo_destroy(VBO *vbo) {
    glDeleteBuffers(1, &vbo->handle);
}

