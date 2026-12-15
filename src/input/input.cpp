#include "input.h"
#include "../state.h"

bool is_valid_key(int key) {
    return key >= 0 && key <= GLFW_KEY_LAST;
}

bool is_valid_mouse_button(int button) {
    return button >= 0 && button <= GLFW_MOUSE_BUTTON_LAST;
}

void internal_key_callback_(GLFWwindow *window, int key, int scancode, int action, int mods) {
    if (!is_valid_key(key)) return;

    Button &btn = state.window.input.key[key];
    if (action == GLFW_PRESS) {
        if (!btn.down) {
            btn.pressed = true;
        }
        btn.down = true;
    } else if (action == GLFW_RELEASE) {
        btn.down = false;
        btn.released = true;
    }
}

void internal_mouse_button_callback_(GLFWwindow *window, int button, int action, int mods) {
    if (!is_valid_mouse_button(button)) return;

    Button &btn = state.window.input.mouse_button[button];
    if (action == GLFW_PRESS) {
        if (!btn.down) {
            btn.pressed = true;
        }
        btn.down = true;
    } else if (action == GLFW_RELEASE) {
        btn.down = false;
        btn.released = true;
    }
}

bool is_key_pressed(int key) {
    if (!is_valid_key(key)) return false;
    return state.window.input.key[key].pressed;
}

bool is_key_held_down(int key) {
    if (!is_valid_key(key)) return false;
    return state.window.input.key[key].down;
}

bool is_key_released(int key) {
    if (!is_valid_key(key)) return false;
    return state.window.input.key[key].released;
}

bool is_mouse_pressed(int mouse) {
    if (!is_valid_mouse_button(mouse)) return false;
    return state.window.input.mouse_button[mouse].pressed;
}

bool is_mouse_held_down(int mouse) {
    if (!is_valid_mouse_button(mouse)) return false;
    return state.window.input.mouse_button[mouse].down;
}

bool is_mouse_released(int mouse) {
    if (!is_valid_mouse_button(mouse)) return false;
    return state.window.input.mouse_button[mouse].released;
}

