/*
  Copyright (C) 1997-2026 Sam Lantinga <slouken@libsdl.org>

  This software is provided 'as-is', without any express or implied
  warranty.  In no event will the authors be held liable for any damages
  arising from the use of this software.

  Permission is granted to anyone to use this software for any purpose,
  including commercial applications, and to alter it and redistribute it
  freely.
*/
#define SDL_MAIN_USE_CALLBACKS 1  /* use the callbacks instead of main() */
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
    //Flag successful state changes
    bool success{ true };

    //If the state needs to be changed
    if( app.gNextState != nullptr )
    {
        success = app.gCurrentState->exit() && success;
        success = app.gNextState->enter() && success;

        //Change the current state ID
        app.gCurrentState = app.gNextState;
        app.gNextState = nullptr;
    }

    return success;
}

/* This function runs once at startup. */
SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[])
{
    auto* app = new AppState{};
    app->gCurrentState = IndexState::get();

    /* Create the window */
    if (!SDL_CreateWindowAndRenderer("Starspotter", constants::kScreenWidth, constants::kScreenHeight, SDL_WINDOW_RESIZABLE, &app->window, &app->renderer)) {
        SDL_Log("Couldn't create window and renderer: %s", SDL_GetError());
        delete app;
        return SDL_APP_FAILURE;
    }
    *appstate = app;
    return SDL_APP_CONTINUE;
}

/* This function runs when a new event (mouse input, keypresses, etc) occurs. */
SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event)
{
    auto& app = *static_cast<AppState*>(appstate);

    app.gCurrentState->handleEvent(app, *event);

    return SDL_APP_CONTINUE;
}

/* This function runs once per frame, and is the heart of the program. */
SDL_AppResult SDL_AppIterate(void *appstate)
{
    // use reference when the object must exist and cannot be null
    auto& app = *static_cast<AppState*>(appstate);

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

    //Change state if needed
    if (changeState(app) == false)
    {
        //Exit on state change failure
        app.gCurrentState->exit();
        app.gCurrentState = ExitState::get();
    }

    if (app.gCurrentState == ExitState::get())
    {
        return SDL_APP_SUCCESS;
    }

    //Each state chooses and clears its own background.
    app.gCurrentState->render(app);

    SDL_RenderPresent(app.renderer);

    return SDL_APP_CONTINUE;
}

/* This function runs once at shutdown. */
void SDL_AppQuit(void *appstate, SDL_AppResult result)
{
    // Use a pointer when null is valid or when you need pointer operations such as delete
    auto* app = static_cast<AppState*>(appstate);
    SDL_DestroyRenderer(app->renderer);
    SDL_DestroyWindow(app->window);
    delete app;
}
