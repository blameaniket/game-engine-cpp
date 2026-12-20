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

bool is_mouse_pressed(int button);
bool is_mouse_held_down(int button);
bool is_mouse_released(int button);

#endif // INPUT_H
