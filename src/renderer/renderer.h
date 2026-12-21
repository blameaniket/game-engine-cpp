#ifndef RENDERER_H
#define RENDERER_H

#include "shader.h"
#include "vao.h"
#include "vbo.h"
#include "../utils/color.h"
#include "../utils/math.h"

#define SHADER_COUNT (SHADER_TEXT + 1)
enum Shader_Type {
    SHADER_NONE,
    SHADER_BASIC_COLOR,
    SHADER_BASIC_TEXTURE,
    SHADER_TEXT
};

struct Renderer {
    Shader shader[SHADER_COUNT];
    VAO vao;
    VBO vbo, ibo;
    Color clear_color;
};

void renderer_init(Renderer *renderer);
void renderer_begin_frame(Renderer *renderer);
void renderer_clear_background(Color clear_color);
void renderer_update(Renderer *renderer);
void renderer_end_frame(Renderer *renderer);
void renderer_shutdown(Renderer *renderer);

void draw_triangle(Renderer *renderer, vec2 point_a, vec2 point_b, vec2 point_c, Color color);

#endif // RENDERER_H
