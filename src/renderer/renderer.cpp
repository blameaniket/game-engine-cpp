#include "glad/glad.h"
#define GLFW_INCLUDE_NONE
#include "GLFW/glfw3.h"

#include "renderer.h"
#include "shader.h"
#include "vao.h"
#include "vbo.h"
#include "../utils/color.h"
#include "../state.h"

void renderer_init(Renderer *renderer) {
    renderer->shader[SHADER_BASIC_COLOR] = create_shader(
            "src/renderer/shaders/basic_color.vert",
            "src/renderer/shaders/basic_color.frag",
            1, (Vertex_Attribute[]){ { .index = 0, .name = "position" } });

    renderer->shader[SHADER_BASIC_TEXTURE] = create_shader(
            "src/renderer/shaders/basic_texture.vert",
            "src/renderer/shaders/basic_texture.frag",
            2, (Vertex_Attribute[]){
            { .index = 0, .name = "position" },
            { .index = 1, .name = "uv" },
            });
    renderer->shader[SHADER_TEXT] = create_shader(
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

void renderer_begin_frame(Renderer *renderer) {
    (void)renderer;
}

void renderer_clear_background(Color clear_color) {
    float r = clear_color.r/255.0f;
    float g = clear_color.g/255.0f;
    float b = clear_color.b/255.0f;
    float a = clear_color.a/255.0f;

    glClearColor(r, g, b, a);
    glClear(GL_COLOR_BUFFER_BIT);
}

void draw_triangle(Renderer *renderer, vec2 point_a, vec2 point_b, vec2 point_c, Color color) {
    vec2 vertices[3] = { point_a, point_b, point_c };
    Shader shader = renderer->shader[SHADER_BASIC_COLOR];
    if (!shader.handle) return;

    float width = (float)state.window.width;
    float height = (float)state.window.height;

    mat4 proj = mat4_ortho(0.0f, width, height, 0.0f, -1.0f, 1.0f);

    glUseProgram(shader.handle);
    GLuint proj_loc = glGetUniformLocation(shader.handle, "projection");
    GLint color_loc = glGetUniformLocation(shader.handle, "color");

    if (proj_loc >= 0) {
        glUniformMatrix4fv(proj_loc, 1, GL_FALSE, proj.m);
    }

    if (color_loc >= 0) {
        glUniform4f(color_loc, color.r / 255.0f, color.g / 255.0f, color.b / 255.0f, color.a / 255.0f);
    }

    vbo_buffer(&renderer->vbo, vertices, 0, sizeof(vertices));
    vao_attr(&renderer->vao, &renderer->vbo, 0, 2, GL_FLOAT, sizeof(vec2), 0);
    glDrawArrays(GL_TRIANGLES, 0, 3);
}

void renderer_end_frame(Renderer *renderer) {
    (void)renderer;
}

void renderer_shutdown(Renderer *renderer) {
    for (size_t i = 0; i < SHADER_COUNT; i++) {
        shader_destroy(renderer->shader[i]);
    }

    vao_destroy(&renderer->vao);
    vbo_destroy(&renderer->vbo);
    vbo_destroy(&renderer->ibo);
}
