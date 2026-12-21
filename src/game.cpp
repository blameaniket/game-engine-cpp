#include "game.h"
#include "state.h"
#include "renderer/renderer.h"

struct Triangle {
    vec2 v1, v2, v3;
    Color color;
};

static Triangle triangle = {0};

void game_init(Game *game) {
    (void)game;
    const char *background = "#282828";
    state.renderer.clear_color = get_color(background);

    int x = state.window.width;
    triangle = {
        .v1 = { static_cast<float>(x/2), 100 },
        .v2 = { 200, 500 },
        .v3 = { static_cast<float>(x - 200), 500 },
        .color = get_color("#FF8033"),
    };

    imgui_layer_init(&state.window.imgui_layer);
}

void game_update(Game *game) {
    (void)game;
    renderer_clear_background(state.renderer.clear_color);
    draw_triangle(&state.renderer, triangle.v1, triangle.v2, triangle.v3, triangle.color);

    imgui_layer_update(&state.window.imgui_layer);
}

void game_shutdown(Game *game) {
    (void)game;
    imgui_layer_destroy(&state.window.imgui_layer);
}

