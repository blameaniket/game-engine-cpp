#include "state.h"
#include "renderer/window.h"
#include "renderer/renderer.h"
#include "renderer/imgui_layer.h"
#include "utils/color.h"

#include <iostream>

#define SCALE 60
#define WINDOW_WIDTH  (SCALE*16)
#define WINDOW_HEIGHT (SCALE*10)

State state {};

void game_init() {
    state.renderer.textures[TEXTURE_RECT] = texture_load("assets/test.png", false, true);
}

void game_update() {
    int size = 400;
    int width = size;
    int height = size;
    int x = (state.window.width - width) / 2;
    int y = (state.window.height - height) / 2;

    draw_texture_rect(&state.renderer, &state.renderer.textures[TEXTURE_RECT], x, y, width, height);
}

void game_run() {
    Window_Opts window_opts;
    window_opts.window_width = WINDOW_WIDTH;
    window_opts.window_height = WINDOW_HEIGHT;
    window_opts.title = "hello world";
    window_opts.target_fps = 60;
    state.window = window_init(window_opts);
    renderer_init(&state.renderer);
    imgui_layer_init(&state.window.imgui_layer);

    const char *background = "#282828";
    state.renderer.clear_color = get_color(background);

    game_init();
    while (!window_should_close(&state.window)) {
        window_poll_events();
        if (is_key_pressed(GLFW_KEY_ESCAPE)) break;

        renderer_begin_frame(&state.renderer);
        renderer_clear_background(state.renderer.clear_color);
        game_update();

        imgui_layer_update(&state.window.imgui_layer);
        renderer_end_frame(&state.renderer);
        window_swap_buffers(&state.window);
    }

    imgui_layer_destroy(&state.window.imgui_layer);
    renderer_shutdown(&state.renderer);
    window_destroy(&state.window);
}
