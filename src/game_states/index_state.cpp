#include "index_state.hpp"

// IndexState Implementation
IndexState *IndexState::get()
{
    // Get static instance
    return &sIndexState;
}

bool IndexState::enter(AppState &app)
{
    // Loading success flag
    bool success = true;

    // Load background
    if (mTitleCard.loadFromFile(app, "src/assets/title.png") == false)
    {
        SDL_Log("Failed to load title card!\n");
        success = false;
    }

    if (mTitleBackgroundTexture.loadFromFile(app, "src/assets/bg.png") == false)
    {
        SDL_Log("Failed to load bg!\n");
        success = false;
    }

    if (mPlayButtonTexture.loadFromFile(app, "src/assets/play.png") == false)
    {
        SDL_Log("Failed to load play button!\n");
        success = false;
    }
    mPlayButton.setTexture(mPlayButtonTexture);

    mTimer.start();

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
    // Free background and text
    mTitleCard.destroy();
    mPlayButtonTexture.destroy();
    mTitleBackgroundTexture.destroy();
    //  mBackgroundTexture.destroy();
    //  mMessageTexture.destroy();
    mTimer.stop();
    return true;
}

void IndexState::handleEvent(AppState &app, SDL_Event &e)
{
    mPlayButton.handleEvent(e);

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
    if (mPlayButton.getState() == LButtonState::MouseDown)
    {
        setNextState(app, MainState::get());
    }
}

void IndexState::render(AppState &app)
{
    if (app.hasEndedOnce == true)
    {
        SDL_SetRenderDrawColor(app.gRenderer, 20, 30, 80, 255);
        mTitleBackgroundTexture.setColor(0, 0, 0);
    }
    else
    {
        SDL_SetRenderDrawColor(app.gRenderer, 0, 0, 0, 255);
        mTitleBackgroundTexture.setColor(0, 0, 50);
    }
    SDL_RenderClear(app.gRenderer);

    // Show the background
    int screenWidth;
    int screenHeight;
    SDL_GetCurrentRenderOutputSize(
        app.gRenderer,
        &screenWidth,
        &screenHeight);

    const float timeSeconds = mTimer.getTicksNS() / 1'000'000'000.0f;
    const float offsetY1 = 10.0f * std::sin(timeSeconds * 2.0f * std::numbers::pi_v<float> / 6.0f);
    const float offsetY2 = 8.0f * std::sin(timeSeconds * 2.0f * std::numbers::pi_v<float> / 6.0f + 5);

    mTitleBackgroundTexture.render(
        app,
        0.0f,
        0.0f,
        nullptr,
        static_cast<float>(screenWidth),
        static_cast<float>(screenHeight));
    mTitleCard.render(app, (screenWidth - mTitleCard.getWidth()) / 2.0f, (screenHeight - mTitleCard.getHeight()) / 2.0f - 70.0f - offsetY1);
    mPlayButton.render(app,
                       (screenWidth - mPlayButton.getWidth()) / 2.0f,
                       (screenHeight - mPlayButton.getHeight()) / 2.0f + 60.0f - offsetY2);

    // Show the message
    //  mMessageTexture.render( ( kScreenWidth - mMessageTexture.getWidth() ) / 2.f, ( kScreenHeight - mMessageTexture.getHeight() ) / 2.f );
}

// Declare static instance
IndexState IndexState::sIndexState;

IndexState::IndexState()
{
    // No public instantiation
}
