#ifndef RENDERER_H
#define RENDERER_H

#include "texture.h"
#include "shader.h"
#include "vao.h"
#include "vbo.h"
#include "../utils/color.h"
#include "../utils/math.h"

enum Shader_Type {
    SHADER_NONE,
    SHADER_BASIC_COLOR,
    SHADER_BASIC_TEXTURE,
    SHADER_TEXT,
    SHADER_COUNT
};

enum Texture_Type {
    TEXTURE_RECT,
    TEXTURE_COUNT
};

struct Renderer {
    Shader shaders[SHADER_COUNT];
    Shader shader;
    Shader_Type current_shader;

    Texture textures[TEXTURE_COUNT];

    Color clear_color;

    VAO vao;
    VBO vbo, ibo;
};

void renderer_init(Renderer *renderer);
void renderer_begin_frame(Renderer *renderer);
void renderer_clear_background(Color clear_color);
void renderer_update(Renderer *renderer);
void renderer_end_frame(Renderer *renderer);
void renderer_shutdown(Renderer *renderer);

void draw_basic_color_indexed(
        Renderer *renderer,
        const vec2 *vertices,
        size_t vertex_count,
        const GLuint *indices,
        size_t index_count,
        Color color);
void draw_triangle(Renderer *renderer, vec2 point_a, vec2 point_b, vec2 point_c, Color color);
void draw_rectangle(Renderer *renderer, int x, int y, int width, int height, Color color);
void draw_texture_rect(
        Renderer *renderer,
        const Texture *texture,
        int x,
        int y,
        int width,
        int height,
        vec2 uv_min = { 0.0f, 0.0f },
        vec2 uv_max = { 1.0f, 1.0f },
        Color tint = { 255, 255, 255, 255 });

#endif // RENDERER_H
