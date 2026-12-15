#ifndef VAO_H
#define VAO_H

#include "glad/glad.h"

struct VAO {
    GLuint handle;
};

void vao_init(VAO *vao);
void vao_bind(VAO *vao);
void vao_attr(VAO *vao, VBO *vbo, GLuint index, GLint size, GLenum type, GLsizei stride, size_t offset);
void vao_destroy(VAO *vao);

#endif // VAO_H
