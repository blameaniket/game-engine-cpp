#ifndef TEXTURE_H
#define TEXTURE_H

#include "glad/glad.h"
#include "../utils/color.h"
#include "../utils/math.h"

struct Texture {
    GLuint handle;
    int width, height;
};

Texture texture_load(const char *path, bool flip_y, bool pixel_art);
void texture_bind(const Texture *texture);
void texture_destroy(Texture *texture);

#endif // TEXTURE_H
