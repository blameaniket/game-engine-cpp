#include "state.h"
#include "renderer/window.h"
#include "renderer/renderer.h"
#include "utils/color.h"

#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

#include <iostream>

State state {};

#define SCALE 60
#define WINDOW_WIDTH  (SCALE*16)
#define WINDOW_HEIGHT (SCALE*10)


int main() {
    Window_Opts window_opts;
    window_opts.window_width = WINDOW_WIDTH;
    window_opts.window_height = WINDOW_HEIGHT;
    window_opts.title = "hello world";
    window_opts.target_fps = 60;
    state.window = window_init(window_opts);
    renderer_init(&state.renderer);

    game_init(&state.game);
    while (!window_should_close(&state.window)) {
        window_poll_events();
        if (is_key_pressed(GLFW_KEY_ESCAPE)) break;

        renderer_begin_frame(&state.renderer);
        game_update(&state.game);

        renderer_end_frame(&state.renderer);
        window_swap_buffers(&state.window);
    }

    game_shutdown(&state.game);
    renderer_shutdown(&state.renderer);
    window_destroy(&state.window);

    return 0;
}

