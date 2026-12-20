#ifndef STATE_H
#define STATE_H

#include "window/window.h"
#include "renderer/renderer.h"

struct State {
    Window window;
    Renderer renderer;
};

extern State state;

#endif // STATE_H
