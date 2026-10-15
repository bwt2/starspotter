#ifndef EXIT_STATE_HPP
#define EXIT_STATE_HPP

#include "core/game_state.hpp"

class ExitState : public GameState
{
public:
    // Static accessor
    static ExitState *get();

    // Transitions
    bool enter(AppState &app) override;
    bool exit(AppState &app) override;

    // Main loop functions
    void handleEvent(AppState &app, SDL_Event &e) override;
    void update(AppState &app) override;
    void render(AppState &app) override;

private:
    // Static instance
    static ExitState sExitState;

    // Private constructor
    ExitState();
};

#endif
