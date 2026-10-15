#include "exit_state.hpp"

ExitState *ExitState::get()
{
    return &sExitState;
}

bool ExitState::enter(AppState &app)
{
    (void)app;
    return true;
}

bool ExitState::exit(AppState &app)
{
    (void)app;
    return true;
}

void ExitState::handleEvent(AppState &app, SDL_Event &e)
{
}

void ExitState::update(AppState &app)
{
}

void ExitState::render(AppState &app)
{
    (void)app;
}

ExitState ExitState::sExitState;

ExitState::ExitState()
{
}
