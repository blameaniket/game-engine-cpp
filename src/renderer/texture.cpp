#include "texture.h"

#define STB_IMAGE_IMPLEMENTATION
#include "external/stb_image.h"

#include <cstdio>

Texture texture_load(const char *path, bool flip_y, bool pixel_art) {
    Texture tex{};

    stbi_set_flip_vertically_on_load(flip_y ? 1 : 0);
    int channels = 0;
    unsigned char *pixels = stbi_load(path, &tex.width, &tex.height, &channels, 4);
    if (!pixels) {
        std::fprintf(stderr, "[ERROR] Failed to load texture: %s\n", path);
        return tex;
    }

    glGenTextures(1, &tex.handle);
    glBindTexture(GL_TEXTURE_2D, tex.handle);

    GLenum filter = pixel_art ? GL_NEAREST : GL_LINEAR;
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, filter);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, filter);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, tex.width, tex.height, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixels);
    glBindTexture(GL_TEXTURE_2D, 0);
    stbi_image_free(pixels);
    return tex;
}

void texture_bind(const Texture *texture) {
    glBindTexture(GL_TEXTURE_2D, texture->handle);
}

void texture_destroy(Texture *texture) {
    if (!texture || texture->handle == 0) return;
    glDeleteTextures(1, &texture->handle);
    texture->handle = 0;
    texture->width = 0;
    texture->height = 0;
}

