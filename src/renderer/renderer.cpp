#include "glad/glad.h"
#include "GLFW/glfw3.h"

#include "renderer.h"
#include "shader.h"
#include "vao.h"
#include "vbo.h"
#include "../utils/color.h"
#include "../state.h"

#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

void renderer_init(Renderer *renderer) {
    float main_scale = ImGui_ImplGlfw_GetContentScaleForMonitor(glfwGetPrimaryMonitor()); // Valid on GLFW 3.3+ only
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;     // Enable Keyboard Controls
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;      // Enable Gamepad Controls
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;         // Enable Docking
    io.ConfigFlags |= ImGuiConfigFlags_ViewportsEnable;       // Enable Multi-Viewport / Platform Windows

    ImGuiStyle& style = ImGui::GetStyle();
    ImGui::StyleColorsDark();
    //ImGui::StyleColorsLight();
    //style.FontSizeBase = 16.0f;           // Default to 13.0f when unspecified, which allows crisp legacy font for non-4K screens.
    style.FrameRounding = 3.0f;
    style.GrabRounding = 3.0f;

    // Setup scaling
    style.ScaleAllSizes(main_scale);        // Bake a fixed style scale. (until we have a solution for dynamic style scaling, changing this requires resetting Style + calling this again)
    style.FontScaleDpi = main_scale;        // Set initial font scale. (in docking branch: using io.ConfigDpiScaleFonts=true automatically overrides this for every window depending on the current monitor)
    io.ConfigDpiScaleFonts = true;          // [Experimental] Automatically overwrite style.FontScaleDpi in Begin() when Monitor DPI changes. This will scale fonts but _NOT_ scale sizes/padding for now.
    io.ConfigDpiScaleViewports = true;      // [Experimental] Scale Dear ImGui and Platform Windows when Monitor DPI changes.

    // When viewports are enabled we tweak WindowRounding/WindowBg so platform windows can look identical to regular ones.
    if (io.ConfigFlags & ImGuiConfigFlags_ViewportsEnable) {
        style.WindowRounding = 0.0f;
        style.Colors[ImGuiCol_WindowBg].w = 1.0f;
    }

    ImGui_ImplGlfw_InitForOpenGL(state.window.handle, true);

    const char* glsl_version = "#version 330";
    ImGui_ImplOpenGL3_Init(glsl_version);

    renderer->shader[SHADER_BASIC_COLOR] = create_shader(
            "src/shader/basic_color.vs",
            "src/shader/basic_color.fs",
            1, { { .index = 0, .name = "position" } });

    renderer->shader[SHADER_BASIC_TEXTURE] = create_shader(
            "src/shader/basic_texture.vs",
            "src/shader/basic_texture.fs",
            2, { 
            { .index = 0, .name = "position" },
            { .index = 1, .name = "uv" },
            });
    renderer->shader[SHADER_TEXT] = create_shader(
            "src/shader/text.vs",
            "src/shader/text.fs",
            2, { 
            { .index = 0, .name = "position" },
            { .index = 1, .name = "uv" },
            });

    vao_init(&renderer->vao);
    vbo_init(&renderer->vbo, GL_ARRAY_BUFFER, false);
    vbo_init(&renderer->ibo, GL_ELEMENT_ARRAY_BUFFER, false);
}

void renderer_begin_frame(Renderer *renderer) {
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
}

void renderer_clear_background(Color clear_color) {
    float r = clear_color.r/255.0f;
    float g = clear_color.g/255.0f;
    float b = clear_color.b/255.0f;
    float a = clear_color.a/255.0f;

    glClearColor(r, g, b, a);
    glClear(GL_COLOR_BUFFER_BIT);
}

void renderer_end_frame(Renderer *renderer) {
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

    ImGuiIO& io = ImGui::GetIO();
    if (io.ConfigFlags & ImGuiConfigFlags_ViewportsEnable) {
        GLFWwindow* backup_current_context = glfwGetCurrentContext();
        ImGui::UpdatePlatformWindows();
        ImGui::RenderPlatformWindowsDefault();
        glfwMakeContextCurrent(backup_current_context);
    }
}

void renderer_shutdown(Renderer *renderer) {
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    for (size_t i = 0; i < SHADER_COUNT; i++) {
        shader_destroy(renderer->shader[i]);
    }

    vao_destroy(&renderer->vao);
    vbo_destroy(&renderer->vbo);
    vbo_destroy(&renderer->ibo);
}

