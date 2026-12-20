#include "input.h"
#include "../state.h"

bool is_key_pressed(int key) {
    if (key < 0 && key > GLFW_KEY_LAST) return false;
    return state.window.input.key[key].pressed;
}

bool is_key_held_down(int key) {
    if (key < 0 && key > GLFW_KEY_LAST) return false;
    return state.window.input.key[key].down;
}

bool is_key_released(int key) {
    if (key < 0 && key > GLFW_KEY_LAST) return false;
    return state.window.input.key[key].released;
}

bool is_mouse_pressed(int button) {
    if (button < 0 && button > GLFW_MOUSE_BUTTON_LAST) return false;
    return state.window.input.mouse_button[button].pressed;
}

bool is_mouse_held_down(int button) {
    if (button < 0 && button > GLFW_MOUSE_BUTTON_LAST) return false;
    return state.window.input.mouse_button[button].down;
}

bool is_mouse_released(int button) {
    if (button < 0 && button > GLFW_MOUSE_BUTTON_LAST) return false;
    return state.window.input.mouse_button[button].released;
}

