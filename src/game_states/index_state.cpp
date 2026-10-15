#include "index_state.hpp"

// IndexState Implementation
IndexState *IndexState::get()
{
    // Get static instance
    return &sIndexState;
}

bool IndexState::enter(AppState &app)
{
    (void)app;
    // Loading success flag
    bool success = true;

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

bool IndexState::exit(AppState &app)
{
    (void)app;
    // Free background and text
    //  mBackgroundTexture.destroy();
    //  mMessageTexture.destroy();

    return true;
}

void IndexState::handleEvent(AppState &app, SDL_Event &e)
{
    // If the user pressed enter
    if ((e.type == SDL_EVENT_KEY_DOWN) && (e.key.key == SDLK_RETURN))
    {
        // Move onto title state
        setNextState(app, MainState::get());
    }
    else if ((e.type == SDL_EVENT_KEY_DOWN) && (e.key.key == SDLK_ESCAPE))
    {
        setNextState(app, ExitState::get());
    }
}

void IndexState::update(AppState &app)
{
}

void IndexState::render(AppState &app)
{
    SDL_SetRenderDrawColor(app.gRenderer, 20, 30, 80, 255);
    SDL_RenderClear(app.gRenderer);

    // Show the background
    //  mBackgroundTexture.render( 0, 0 );

    // Show the message
    //  mMessageTexture.render( ( kScreenWidth - mMessageTexture.getWidth() ) / 2.f, ( kScreenHeight - mMessageTexture.getHeight() ) / 2.f );
}

// Declare static instance
IndexState IndexState::sIndexState;

IndexState::IndexState()
{
    // No public instantiation
}
