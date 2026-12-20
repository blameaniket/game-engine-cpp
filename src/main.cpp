#include "state.h"
#include "window/window.h"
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

struct Triangle {
    vec2 v1, v2, v3;
    Color color;
};

int main() {
    Window_Opts window_opts;
    window_opts.window_width = WINDOW_WIDTH;
    window_opts.window_height = WINDOW_HEIGHT;
    window_opts.title = "hello world";
    window_opts.target_fps = 60;
    state.window = window_init(window_opts);

    renderer_init(&state.renderer);

    const char *background = "#282828";
    Color clear_color = get_color(background);

    bool show_demo_window = true;

    int x = state.window.width;
    Triangle triangle = {
        .v1 = { static_cast<float>(x/2), 100 },
        .v2 = { 200, 500 },
        .v3 = { static_cast<float>(x - 200), 500 },
        .color = get_color("#FF8033"),
    };

    while (!window_should_close(&state.window)) {
        window_poll_events();
        if (is_key_pressed(GLFW_KEY_ESCAPE)) break;

        renderer_begin_frame(&state.renderer);
        renderer_clear_background(clear_color);

        draw_triangle(&state.renderer, triangle.v1, triangle.v2, triangle.v3, triangle.color);

        // ImGui::Begin("Debug");
        // ImGuiIO& io = ImGui::GetIO();
        // ImGui::Text("Application average %.3f ms/frame (%.1f FPS)", 1000.0f / io.Framerate, io.Framerate);
        // ImGui::End();
        //
        // if (show_demo_window) ImGui::ShowDemoWindow(&show_demo_window);
        renderer_end_frame(&state.renderer);

        window_swap_buffers(&state.window);
    }

    renderer_shutdown(&state.renderer);
    window_destroy(&state.window);
    return 0;
}

