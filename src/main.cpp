/*
  Copyright (C) 1997-2026 Sam Lantinga <slouken@libsdl.org>

  This software is provided 'as-is', without any express or implied
  warranty.  In no event will the authors be held liable for any damages
  arising from the use of this software.

  Permission is granted to anyone to use this software for any purpose,
  including commercial applications, and to alter it and redistribute it
  freely.
*/
#define SDL_MAIN_USE_CALLBACKS 1 /* use the callbacks instead of main() */
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>
#include <SDL3_mixer/SDL_mixer.h>
#include <string>

#include "core/constants.hpp"
#include "core/game_state.hpp"
#include "game_states/index_state.hpp"
#include "game_states/exit_state.hpp"
#include "core/app_state.hpp"

bool changeState(AppState &app)
{
    // Flag successful state changes
    bool success{true};

    // If the state needs to be changed
    if (app.gNextState != nullptr)
    {
        success = app.gCurrentState->exit(app) && success;
        success = app.gNextState->enter(app) && success;

        // Change the current state ID
        app.gCurrentState = app.gNextState;
        app.gNextState = nullptr;
    }

    return success;
}

bool loadMedia(AppState &app)
{
    bool success{true};
    MIX_Audio *musicAudio = MIX_LoadAudio(app.gMixer, "./src/assets/bgm.ogg", false);

    if (musicAudio == nullptr)
    {
        SDL_Log("Unable to load music! SDL_mixer error: %s\n", SDL_GetError());
        success = false;
    }

    if (app.gMusicTrack = MIX_CreateTrack(app.gMixer); app.gMusicTrack == nullptr)
    {
        SDL_Log("Failed to create music track! SDL_mixer Error: %s\n", SDL_GetError());
        success = false;
    }

    // 0.0 = silent, 0.5 = half volume, 1.0 = full volume
    if (!MIX_SetTrackGain(app.gMusicTrack, 0.05f))
    {
        SDL_Log("Failed to set music volume: %s", SDL_GetError());
    }

    if (app.gMusicTrack != nullptr && app.gMixer != nullptr && musicAudio != nullptr)
    {
        // has reference count
        MIX_SetTrackAudio(app.gMusicTrack, musicAudio);
    }
    MIX_DestroyAudio(musicAudio);

    return success;
}

/* This function runs once at startup. */
SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[])
{
    auto *app = new AppState{};

    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) == false)
    {
        SDL_Log("SDL could not initialize! SDL error: %s\n", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    /* Create the window */
    if (!SDL_CreateWindowAndRenderer("Starspotter", constants::kScreenWidth, constants::kScreenHeight, 0, &app->gWindow, &app->gRenderer))
    {
        SDL_Log("Couldn't create window and renderer: %s", SDL_GetError());
        delete app;
        return SDL_APP_FAILURE;
    }

    if (SDL_SetRenderVSync(app->gRenderer, 1) == false)
    {
        SDL_Log("Could not enable VSync! SDL error: %s\n", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    if (MIX_Init() == false)
    {
        SDL_Log("SDL_mixer could not initialize! SDL_mixer Error: %s\n", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    if (app->gMixer = MIX_CreateMixerDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, nullptr); app->gMixer == nullptr)
    {
        SDL_Log("SDL_mixer could not create mixer! SDL_mixer Error: %s\n", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    if (loadMedia(*app) == false)
    {
        SDL_Log("Failed to load media!");
        return SDL_APP_FAILURE;
    }

    app->gCurrentState = IndexState::get();

    if (app->gCurrentState->enter(*app) == false)
    {
        app->gCurrentState->exit(*app);
        app->gCurrentState = ExitState::get();
    }

    *appstate = app;
    return SDL_APP_CONTINUE;
}

/* This function runs when a new event (mouse input, keypresses, etc) occurs. */
SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event)
{
    auto &app = *static_cast<AppState *>(appstate);

    app.gCurrentState->handleEvent(app, *event);

    return SDL_APP_CONTINUE;
}

/* This function runs once per frame, and is the heart of the program. */
SDL_AppResult SDL_AppIterate(void *appstate)
{
    // use reference when the object must exist and cannot be null
    auto &app = *static_cast<AppState *>(appstate);

    app.gCapTimer.start();

    app.gCurrentState->update(app);

    // const char *message = "Hello World 2!";
    // int w = 0, h = 0;
    // float x, y;
    // const float scale = 4.0f;

    // /* Center the message and scale it up */
    // SDL_GetCurrentRenderOutputSize(app.renderer, &w, &h);
    // SDL_SetRenderScale(app.renderer, scale, scale);
    // x = ((w / scale) - SDL_DEBUG_TEXT_FONT_CHARACTER_SIZE * SDL_strlen(message)) / 2;
    // y = ((h / scale) - SDL_DEBUG_TEXT_FONT_CHARACTER_SIZE) / 2;

    // Change state if needed
    if (changeState(app) == false)
    {
        // Exit on state change failure
        app.gCurrentState->exit(app);
        app.gCurrentState = ExitState::get();
    }

    if (app.gCurrentState == ExitState::get())
    {
        return SDL_APP_SUCCESS;
    }

    // Each state chooses and clears its own background.
    app.gCurrentState->render(app);

    SDL_RenderPresent(app.gRenderer);

    constexpr std::uint64_t targetNsPerFrame = 1000000000 / constants::kScreenFps;
    const std::uint64_t elapsedNs = app.gCapTimer.getTicksNS();

    // if time remaining in frame
    if (elapsedNs < targetNsPerFrame)
    {
        // Sleep remaining frame time
        SDL_DelayNS(targetNsPerFrame - elapsedNs);
    }
    return SDL_APP_CONTINUE;
}

/* This function runs once at shutdown. */
void SDL_AppQuit(void *appstate, SDL_AppResult result)
{
    // Use a pointer when null is valid or when you need pointer operations such as delete
    auto *app = static_cast<AppState *>(appstate);

    if (app != nullptr)
    {
        // Free music track
        MIX_DestroyTrack(app->gMusicTrack);
        app->gMusicTrack = nullptr;

        // Free the mixer
        MIX_DestroyMixer(app->gMixer);
        app->gMixer = nullptr;

        SDL_DestroyRenderer(app->gRenderer);
        app->gRenderer = nullptr;

        SDL_DestroyWindow(app->gWindow);
        app->gWindow = nullptr;

        delete app;
        app = nullptr;
    }

    MIX_Quit();
    SDL_Quit();
}
