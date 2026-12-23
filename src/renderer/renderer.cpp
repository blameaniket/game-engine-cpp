#include "glad/glad.h"
#define GLFW_INCLUDE_NONE
#include "GLFW/glfw3.h"

#include "renderer.h"
#include "shader.h"
#include "vao.h"
#include "vbo.h"
#include "../utils/color.h"
#include "../state.h"

#include <cstddef>

struct Textured_Vertex {
    vec2 position;
    vec2 uv;
};

void renderer_init(Renderer *renderer) {
    renderer->shaders[SHADER_BASIC_COLOR] = create_shader(
            "src/renderer/shaders/basic_color.vert",
            "src/renderer/shaders/basic_color.frag",
            1, (Vertex_Attribute[]){ { .index = 0, .name = "position" } });

    renderer->shaders[SHADER_BASIC_TEXTURE] = create_shader(
            "src/renderer/shaders/basic_texture.vert",
            "src/renderer/shaders/basic_texture.frag",
            2, (Vertex_Attribute[]){
            { .index = 0, .name = "position" },
            { .index = 1, .name = "uv" },
            });
    renderer->shaders[SHADER_TEXT] = create_shader(
            "src/renderer/shaders/text.vert",
            "src/renderer/shaders/text.frag",
            2, (Vertex_Attribute[]){
            { .index = 0, .name = "position" },
            { .index = 1, .name = "uv" },
            });

    vao_init(&renderer->vao);
    vbo_init(&renderer->vbo, GL_ARRAY_BUFFER, false);
    vbo_init(&renderer->ibo, GL_ELEMENT_ARRAY_BUFFER, false);
}

void renderer_shutdown(Renderer *renderer) {
    for (size_t i = 0; i < SHADER_COUNT; i++) {
        shader_destroy(renderer->shaders[i]);
    }

    for (size_t i = 0; i < TEXTURE_COUNT; i++) {
        texture_destroy(&renderer->textures[i]);
    }

    vao_destroy(&renderer->vao);
    vbo_destroy(&renderer->vbo);
    vbo_destroy(&renderer->ibo);
}

void renderer_begin_frame(Renderer *renderer) {
    (void)renderer;
}

void renderer_update(Renderer *renderer) {
    (void)renderer;
}

void renderer_end_frame(Renderer *renderer) {
    (void)renderer;
}

void renderer_clear_background(Color clear_color) {
    float r = clear_color.r / 255.0f;
    float g = clear_color.g / 255.0f;
    float b = clear_color.b / 255.0f;
    float a = clear_color.a / 255.0f;

    glClearColor(r, g, b, a);
    glClear(GL_COLOR_BUFFER_BIT);
}

void draw_basic_color_indexed(Renderer *renderer, const vec2 *vertices, size_t vertex_count, const GLuint *indices, size_t index_count, Color color) {
    Shader shader = renderer->shaders[SHADER_BASIC_COLOR];
    if (!shader.handle) return;

    float width = (float)state.window.width;
    float height = (float)state.window.height;
    mat4 proj = mat4_ortho(0.0f, width, height, 0.0f, -1.0f, 1.0f);

    glUseProgram(shader.handle);

    GLint proj_loc = glGetUniformLocation(shader.handle, "projection");
    GLint color_loc = glGetUniformLocation(shader.handle, "color");

    if (proj_loc >= 0) {
        glUniformMatrix4fv(proj_loc, 1, GL_FALSE, proj.m);
    }

    if (color_loc >= 0) {
        glUniform4f(
                color_loc,
                color.r / 255.0f,
                color.g / 255.0f,
                color.b / 255.0f,
                color.a / 255.0f);
    }

    vao_bind(&renderer->vao);
    glDisableVertexAttribArray(1);

    vbo_buffer(&renderer->vbo, vertices, 0, sizeof(vec2) * vertex_count);
    vao_attr(&renderer->vao, &renderer->vbo, 0, 2, GL_FLOAT, sizeof(vec2), 0);

    vbo_buffer(&renderer->ibo, indices, 0, sizeof(GLuint) * index_count);
    glDrawElements(GL_TRIANGLES, (GLsizei)index_count, GL_UNSIGNED_INT, 0);
}

void draw_triangle(Renderer *renderer, vec2 point_a, vec2 point_b, vec2 point_c, Color color) {
    vec2 vertices[3] = { point_a, point_b, point_c };
    GLuint indices[3] = { 0, 1, 2 };

    draw_basic_color_indexed(renderer, vertices, 3, indices, 3, color);
}

void draw_rectangle(Renderer *renderer, int x, int y, int width, int height, Color color) {
    if (width <= 0 || height <= 0) return;

    float x0 = (float)x;
    float y0 = (float)y;
    float x1 = (float)(x + width);
    float y1 = (float)(y + height);

    vec2 vertices[4] = {
        { x0, y0 }, // top-left
        { x1, y0 }, // top-right
        { x1, y1 }, // bottom-right
        { x0, y1 }, // bottom-left
    };

    GLuint indices[6] = {
        0, 1, 2,
        0, 2, 3,
    };

    draw_basic_color_indexed(renderer, vertices, 4, indices, 6, color);
}

void draw_texture_rect(Renderer *renderer, const Texture *texture, int x, int y, int width, int height, vec2 uv_min, vec2 uv_max, Color tint) {
    if (!texture || texture->handle == 0 || width <= 0 || height <= 0) return;

    Shader shader = renderer->shaders[SHADER_BASIC_TEXTURE];
    if (!shader.handle) return;

    float win_w = (float)state.window.width;
    float win_h = (float)state.window.height;
    mat4 proj = mat4_ortho(0.0f, win_w, win_h, 0.0f, -1.0f, 1.0f);

    float x0 = (float)x;
    float y0 = (float)y;
    float x1 = (float)(x + width);
    float y1 = (float)(y + height);

    Textured_Vertex vertices[4] = {
        { { x0, y0 }, { uv_min.x, uv_min.y } }, // top-left
        { { x1, y0 }, { uv_max.x, uv_min.y } }, // top-right
        { { x1, y1 }, { uv_max.x, uv_max.y } }, // bottom-right
        { { x0, y1 }, { uv_min.x, uv_max.y } }, // bottom-left
    };

    const GLuint indices[6] = { 0, 1, 2, 0, 2, 3 };

    glUseProgram(shader.handle);

    GLint proj_loc = glGetUniformLocation(shader.handle, "projection");
    GLint tint_loc = glGetUniformLocation(shader.handle, "tint");
    GLint tex_loc  = glGetUniformLocation(shader.handle, "texture0");

    if (proj_loc >= 0) {
        glUniformMatrix4fv(proj_loc, 1, GL_FALSE, proj.m);
    }
    if (tint_loc >= 0) {
        glUniform4f(
                tint_loc,
                tint.r / 255.0f,
                tint.g / 255.0f,
                tint.b / 255.0f,
                tint.a / 255.0f);
    }
    if (tex_loc >= 0) {
        glUniform1i(tex_loc, 0);
    }

    glActiveTexture(GL_TEXTURE0);
    texture_bind(texture);

    vao_bind(&renderer->vao);
    vbo_buffer(&renderer->vbo, vertices, 0, sizeof(vertices));
    vao_attr(&renderer->vao, &renderer->vbo, 0, 2, GL_FLOAT, sizeof(Textured_Vertex), offsetof(Textured_Vertex, position));
    vao_attr(&renderer->vao, &renderer->vbo, 1, 2, GL_FLOAT, sizeof(Textured_Vertex), offsetof(Textured_Vertex, uv));

    vbo_buffer(&renderer->ibo, indices, 0, sizeof(indices));
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
}

