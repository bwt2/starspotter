#ifndef APP_STATE_HPP
#define APP_STATE_HPP

#include <SDL3/SDL.h>
#include <SDL3_mixer/SDL_mixer.h>

class GameState;

struct AppState
{
    SDL_Window *gWindow{nullptr};
    SDL_Renderer *gRenderer{nullptr};

    // The mixer to output to
    MIX_Mixer *gMixer{nullptr};

    // The track containing music that will be played
    MIX_Track *gMusicTrack{nullptr};

    GameState *gCurrentState{nullptr};
    GameState *gNextState{nullptr};
};

#endif