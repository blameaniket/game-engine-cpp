#include "glad/glad.h"
#define GLFW_INCLUDE_NONE
#include "GLFW/glfw3.h"

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <dwmapi.h>
#define GLFW_EXPOSE_NATIVE_WIN32
#include <GLFW/glfw3native.h>

#ifndef DWMWA_USE_IMMERSIVE_DARK_MODE
#define DWMWA_USE_IMMERSIVE_DARK_MODE 20
#endif
#endif

#include <iostream>
#include <format>

#include "imgui.h"
#include "imgui_impl_glfw.h"

#include "window.h"
#include "../state.h"
#include "../input/input.h"

static void internal_framebuf_size_callback_(GLFWwindow *window, int width, int height) {
    (void)window;
    glViewport(0, 0, width, height);
    state.window.width = width;
    state.window.height = height;
}

static void internal_key_callback_(GLFWwindow *window, int key, int scancode, int action, int mods) {
    (void)window; (void)scancode; (void)mods;
    if (key < 0 && key > GLFW_KEY_LAST) return;

    if (action == GLFW_PRESS) {
        if (!state.window.input.key[key].down) {
            state.window.input.key[key].pressed = true;
        }
        state.window.input.key[key].down = true;
    } else if (action == GLFW_RELEASE) {
        state.window.input.key[key].down = false;
        state.window.input.key[key].released = true;
    }
}

static void internal_mouse_button_callback_(GLFWwindow *window, int button, int action, int mods) {
    (void)window; (void)mods;
    if (button < 0 && button > GLFW_MOUSE_BUTTON_LAST) return;

    if (action == GLFW_PRESS) {
        if (!state.window.input.mouse_button[button].down) {
            state.window.input.mouse_button[button].pressed = true;
        }
        state.window.input.mouse_button[button].down = true;
    } else if (action == GLFW_RELEASE) {
        state.window.input.mouse_button[button].down = false;
        state.window.input.mouse_button[button].released = true;
    }
}

static void internal_glfw_error_callback_(int code, const char *description) {
    fprintf(stderr, "[ERROR] GLFW error %d: %s\n", code, description);
}

Window window_init(Window_Opts window_opts) {
    Window window {};
    window.width = window_opts.window_width;
    window.height = window_opts.window_height;
    window.title = window_opts.title;
    window.target_fps = window_opts.target_fps;

    glfwSetErrorCallback(internal_glfw_error_callback_);

    if (!glfwInit()) {
        std::cout << std::format("[ERROR] Failed to initialize GLFW\n");
        std::exit(EXIT_FAILURE);
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    window.handle = glfwCreateWindow(window.width, window.height, window.title.c_str(), NULL, NULL);
    if (!window.handle) {
        std::cout << std::format("[ERROR] Failed to create GLFW Window\n");
        glfwTerminate();
        std::exit(EXIT_FAILURE);
    }

#ifdef _WIN32
    HWND hwnd = glfwGetWin32Window(window.handle);
    BOOL use_dark_mode = TRUE;
    DwmSetWindowAttribute(hwnd, DWMWA_USE_IMMERSIVE_DARK_MODE, &use_dark_mode, sizeof(use_dark_mode));
#endif

    glfwMakeContextCurrent(window.handle);
    glfwSwapInterval(1); // Enable V-Sync by default

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        fprintf(stderr, "[ERROR] Failed to initialize GLAD OpenGL loader\n");
        exit(EXIT_FAILURE);
    }

    glfwSetFramebufferSizeCallback(window.handle, internal_framebuf_size_callback_);
    glfwSetKeyCallback(window.handle, internal_key_callback_);
    glfwSetMouseButtonCallback(window.handle, internal_mouse_button_callback_);

    return window;
}

bool window_should_close(Window *window) {
    return glfwWindowShouldClose(window->handle);
}

void window_poll_events() {
    glfwPollEvents();
}

void window_swap_buffers(Window *window) {
    glfwSwapBuffers(window->handle);
}

void window_destroy(Window *window) {
    glfwDestroyWindow(window->handle);
    glfwTerminate();
}

