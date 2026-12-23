#ifndef STATE_H
#define STATE_H

#include "renderer/window.h"
#include "renderer/renderer.h"
#include "game.h"

struct State {
    Window window;
    Renderer renderer;
};

extern State state;

#endif // STATE_H
