#ifndef INDEX_STATE_HPP
#define INDEX_STATE_HPP

#include <cmath>
#include <numbers>

#include "core/game_state.hpp"
#include "utils/state.hpp"
#include "game_states/exit_state.hpp"
#include "game_states/main_state.hpp"
#include "core/l_timer.hpp"
#include "core/l_button.hpp"
#include "core/l_texture.hpp"

class IndexState : public GameState
{
public:
    // Static accessor
    static IndexState *get();

    // Transitions
    bool enter(AppState &app) override;
    bool exit(AppState &app) override;

    // Main loop functions
    void handleEvent(AppState &app, SDL_Event &e) override;
    void update(AppState &app) override;
    void render(AppState &app) override;

private:
    // Static instance
    static IndexState sIndexState;

    // member variables
    LTimer mTimer;

    LTexture mTitleCard;
    LTexture mPlayButtonTexture;
    LTexture mTitleBackgroundTexture;
    LButton mPlayButton;

    // Private constructor
    IndexState();
};

#endif
