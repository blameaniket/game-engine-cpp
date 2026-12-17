#ifndef INPUT_H
#define INPUT_H

#define GLFW_INCLUDE_NONE
#include "GLFW/glfw3.h"

struct Button {
    bool pressed, down, released;
};

struct Input {
    Button key[GLFW_KEY_LAST];
    Button mouse_button[GLFW_MOUSE_BUTTON_LAST];
};

bool is_key_pressed(int key);
bool is_key_held_down(int key);
bool is_key_released(int key);

bool is_mouse_pressed(int mouse);
bool is_mouse_held_down(int mouse);
bool is_mouse_released(int mouse);

void internal_key_callback_(GLFWwindow *window, int key, int scancode, int action, int mods);
void internal_mouse_button_callback_(GLFWwindow *window, int button, int action, int mods);

#endif // INPUT_H
