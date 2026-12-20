#ifndef WINDOW_H
#define WINDOW_H

#include <string>

#define GLFW_INCLUDE_NONE
#include "GLFW/glfw3.h"

#include "../input/input.h"
#include "../imgui_layer/imgui_layer.h"

struct Window_Opts {
    int window_width, window_height;
    std::string title;
    float target_fps;
};

struct Window {
    GLFWwindow *handle;
    int width, height;
    std::string title;

    float current_fps;
    float target_fps;
    float current_frame_time;
    float last_frame_time;

    Input input;
    Imgui_Layer imgui_layer;
};

Window window_init(Window_Opts window_opts);
bool window_should_close(Window *window);
void window_poll_events();
void window_swap_buffers(Window *window);
void window_destroy(Window *window);

#endif // WINDOW_H
