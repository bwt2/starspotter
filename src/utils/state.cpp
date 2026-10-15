#include "state.hpp"

void setNextState(AppState &app, GameState *newState)
{
    // If the user doesn't want to exit
    if (app.gNextState != ExitState::get())
    {
        // Set the next state
        app.gNextState = newState;
    }
}