#include "main_state.hpp"

// MainState Implementation
MainState *MainState::get()
{
    // Get static instance
    return &sMainState;
}

bool MainState::enter(AppState &app)
{
    // Loading success flag
    bool success = true;

    if (MIX_TrackPlaying(app.gMusicTrack) == false && MIX_TrackPaused(app.gMusicTrack) == false)
    {
        // Play the music
        SDL_PropertiesID props = SDL_CreateProperties();
        SDL_SetNumberProperty(props, MIX_PROP_PLAY_LOOPS_NUMBER, -1);
        MIX_PlayTrack(app.gMusicTrack, props);
        SDL_DestroyProperties(props);
    }

    // Load background
    //  if( mBackgroundTexture.loadFromFile( "19-state-machines/intro-bg.png" ) == false )
    //  {
    //      SDL_Log( "Failed to intro background!\n" );
    //      success = false;
    //  }

    // Load text
    //  SDL_Color textColor{ 0x00, 0x00, 0x00, 0xFF };
    //  if( mMessageTexture.loadFromRenderedText( "Lazy Foo' Productions Presents...", textColor ) == false )
    //  {
    //      SDL_Log( "Failed to render intro text!\n" );
    //      success = false;
    //  }

    return success;
}

bool MainState::exit(AppState &app)
{
    (void)app;
    // Free background and text
    //  mBackgroundTexture.destroy();
    //  mMessageTexture.destroy();

    return true;
}

void MainState::handleEvent(AppState &app, SDL_Event &e)
{
    if ((e.type == SDL_EVENT_KEY_DOWN) && (e.key.key == SDLK_ESCAPE))
    {
        setNextState(app, ExitState::get());
    }
}

void MainState::update(AppState &app)
{
}

void MainState::render(AppState &app)
{
    SDL_SetRenderDrawColor(app.gRenderer, 70, 20, 80, 255);
    SDL_RenderClear(app.gRenderer);

    // Show the background
    //  mBackgroundTexture.render( 0, 0 );

    // Show the message
    //  mMessageTexture.render( ( kScreenWidth - mMessageTexture.getWidth() ) / 2.f, ( kScreenHeight - mMessageTexture.getHeight() ) / 2.f );
}

// Declare static instance
MainState MainState::sMainState;

MainState::MainState()
{
    // No public instantiation
}
