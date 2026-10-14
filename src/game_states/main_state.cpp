#include "main_state.hpp"

//MainState Implementation
MainState* MainState::get()
{
    //Get static instance
    return &sMainState;
}


bool MainState::enter()
{
    //Loading success flag
    bool success = true;

    //Load background
    // if( mBackgroundTexture.loadFromFile( "19-state-machines/intro-bg.png" ) == false )
    // {
    //     SDL_Log( "Failed to intro background!\n" );
    //     success = false;
    // }

    //Load text
    // SDL_Color textColor{ 0x00, 0x00, 0x00, 0xFF };
    // if( mMessageTexture.loadFromRenderedText( "Lazy Foo' Productions Presents...", textColor ) == false )
    // {
    //     SDL_Log( "Failed to render intro text!\n" );
    //     success = false;
    // }

    return success;
}

bool MainState::exit()
{
    //Free background and text
    // mBackgroundTexture.destroy();
    // mMessageTexture.destroy();

    return true;
}

void MainState::handleEvent(AppState& app, SDL_Event& e)
{
    if ((e.type == SDL_EVENT_KEY_DOWN) && (e.key.key == SDLK_ESCAPE ))
    {
        setNextState(app, ExitState::get());
    }
}

void MainState::update(AppState& app)
{

}

void MainState::render(AppState& app)
{
    SDL_SetRenderDrawColor(app.renderer, 70, 20, 80, 255);
    SDL_RenderClear(app.renderer);

    //Show the background
    // mBackgroundTexture.render( 0, 0 );

    //Show the message
    // mMessageTexture.render( ( kScreenWidth - mMessageTexture.getWidth() ) / 2.f, ( kScreenHeight - mMessageTexture.getHeight() ) / 2.f );
}

//Declare static instance
MainState MainState::sMainState;

MainState::MainState()
{
    //No public instantiation
}
