#ifndef IMGUI_LAYER
#define IMGUI_LAYER

#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"


struct Imgui_Layer {
    ImGuiIO *io;
    ImGuiStyle *style;

    bool show_demo_window;
};

void imgui_layer_init(Imgui_Layer *layer);
void imgui_layer_update(Imgui_Layer *layer);
void imgui_layer_destroy(Imgui_Layer *layer);

#endif // IMGUI_LAYER
