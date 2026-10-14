#ifndef APP_STATE_HPP
#define APP_STATE_HPP

#include <SDL3/SDL.h>

class GameState;

struct AppState {
    SDL_Window *window {nullptr};
    SDL_Renderer *renderer {nullptr};

    GameState* gCurrentState{nullptr};
    GameState* gNextState{nullptr};
};

#endif