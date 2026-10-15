#ifndef STATE_HPP
#define STATE_HPP

#include "game_states/exit_state.hpp"
#include "core/game_state.hpp"
#include "core/app_state.hpp"

void setNextState(AppState &app, GameState *newState);

#endif
