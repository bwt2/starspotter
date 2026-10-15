#ifndef GAME_STATE_HPP
#define GAME_STATE_HPP

#include <SDL3/SDL.h>

struct AppState;

class GameState
{
public:
    // State transitions
    virtual bool enter(AppState &app) = 0;
    virtual bool exit(AppState &app) = 0;

    // Main loop functions
    virtual void handleEvent(AppState &app, SDL_Event &e) = 0;
    virtual void update(AppState &app) = 0;
    virtual void render(AppState &app) = 0;

    // Make sure to call child destructors
    virtual ~GameState() = default;
};

#endif
