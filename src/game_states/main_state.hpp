#ifndef MAIN_STATE_HPP
#define MAIN_STATE_HPP

#include "core/game_state.hpp"
#include "utils/state.hpp"
#include "game_states/exit_state.hpp"

class MainState : public GameState
{
public:
    // Static accessor
    static MainState *get();

    // Transitions
    bool enter(AppState &app) override;
    bool exit(AppState &app) override;

    // Main loop functions
    void handleEvent(AppState &app, SDL_Event &e) override;
    void update(AppState &app) override;
    void render(AppState &app) override;

private:
    // Static instance
    static MainState sMainState;

    // Private constructor
    MainState();
};

#endif
