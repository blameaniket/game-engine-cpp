#include "imgui_layer.h"
#include "../state.h"

#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

void imgui_layer_init(Imgui_Layer *layer) {
    float main_scale = ImGui_ImplGlfw_GetContentScaleForMonitor(glfwGetPrimaryMonitor()); // Valid on GLFW 3.3+ only
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    layer->io = &ImGui::GetIO();
    layer->style = &ImGui::GetStyle();

    layer->io->ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;     // Enable Keyboard Controls
    layer->io->ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;      // Enable Gamepad Controls
    layer->io->ConfigFlags |= ImGuiConfigFlags_DockingEnable;         // Enable Docking
    layer->io->ConfigFlags |= ImGuiConfigFlags_ViewportsEnable;       // Enable Multi-Viewport / Platform Windows

    ImGui::StyleColorsDark();
    layer->style->FrameRounding = 3.0f;
    layer->style->GrabRounding = 3.0f;

    layer->style->ScaleAllSizes(main_scale);
    layer->style->FontScaleDpi = main_scale;
    layer->io->ConfigDpiScaleFonts = true;
    layer->io->ConfigDpiScaleViewports = true;

    if (layer->io->ConfigFlags & ImGuiConfigFlags_ViewportsEnable) {
        layer->style->WindowRounding = 0.0f;
        layer->style->Colors[ImGuiCol_WindowBg].w = 1.0f;
    }

    ImGui_ImplGlfw_InitForOpenGL(state.window.handle, true);

    const char* glsl_version = "#version 330";
    ImGui_ImplOpenGL3_Init(glsl_version);

    layer->show_demo_window = false;
}

void imgui_layer_update(Imgui_Layer *layer) {
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
    {
        ImGui::Begin("Debug");
        ImGui::Text("Application average %.3f ms/frame (%.1f FPS)", 1000.0f / layer->io->Framerate, layer->io->Framerate);
        ImGui::End();
        
        if (layer->show_demo_window) ImGui::ShowDemoWindow(&layer->show_demo_window);
    }
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

    if (layer->io->ConfigFlags & ImGuiConfigFlags_ViewportsEnable) {
        GLFWwindow* backup_current_context = glfwGetCurrentContext();
        ImGui::UpdatePlatformWindows();
        ImGui::RenderPlatformWindowsDefault();
        glfwMakeContextCurrent(backup_current_context);
    }
}

void imgui_layer_destroy(Imgui_Layer *layer) {
    (void)layer;
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
}

