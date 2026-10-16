#include "main_state.hpp"
#include <iostream>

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

    mSelectedId1.reset();
    mSelectedId2.reset();
    mSelectionFramesRemaining = 0;
    mSelectionJustCompleted = false;

    if (mMapTexture.loadFromFile(app, "src/assets/map.png") == false)
    {
        SDL_Log("Failed to load map texture!\n");
        success = false;
    }

    if (!mStarSpriteTexture.loadFromFile(
            app,
            "src/assets/star-sprite-100x100.png"))
    {
        SDL_Log("Failed to load clickable star texture!\n");
        success = false;
    }

    for (auto &button : mClickableStars)
    {
        button.setTexture(mStarSpriteTexture);
    }

    if (!mCenterStarTexture.loadFromFile(
            app,
            "src/assets/star-sprite-100x100.png"))
    {
        SDL_Log("Failed to load center star!");
        success = false;
    }

    mCenterStarTexture.setColor(255, 215, 0);

    if (MIX_TrackPlaying(app.gMusicTrack) == false && MIX_TrackPaused(app.gMusicTrack) == false)
    {
        // Play the music
        SDL_PropertiesID props = SDL_CreateProperties();
        SDL_SetNumberProperty(props, MIX_PROP_PLAY_LOOPS_NUMBER, 0);
        MIX_PlayTrack(app.gMusicTrack, props);
        SDL_DestroyProperties(props);
    }

    mTimer.start();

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
    mStarSpriteTexture.destroy();
    mMapTexture.destroy();
    mCenterStarTexture.destroy();
    mTimer.stop();
    return true;
}

void MainState::handleEvent(AppState &app, SDL_Event &e)
{
    if (!mShowMapTexture &&
        (e.type == SDL_EVENT_MOUSE_MOTION ||
         e.type == SDL_EVENT_MOUSE_BUTTON_DOWN ||
         e.type == SDL_EVENT_MOUSE_BUTTON_UP))
    {
        for (auto &button : mClickableStars)
        {
            button.handleEvent(e);
        }
    }

    if (!mShowMapTexture &&
        !(mSelectedId1 && mSelectedId2) &&
        e.type == SDL_EVENT_MOUSE_BUTTON_DOWN &&
        e.button.button == SDL_BUTTON_LEFT)
    {
        for (const auto &star : mStars)
        {
            if (mClickableStars[star.id].getState() !=
                LButtonState::MouseDown)
            {
                continue;
            }

            if (!mSelectedId1)
            {
                mSelectedId1 = star.id;
            }
            else if (!mSelectedId2 && star.id != *mSelectedId1)
            {
                mSelectedId2 = star.id;
            }

            if (mSelectedId1 && mSelectedId2)
            {
                const std::string edgeId =
                    makeEdgeId(*mSelectedId1, *mSelectedId2);

                if (mEdges.contains(edgeId))
                {
                    mVisibleEdges.insert(edgeId);
                }

                // pulse both stars orange -> white
                mSelectionFramesRemaining = 20;
                mSelectionJustCompleted = true;
            }
            break;
        }
    }

    if (e.type == SDL_EVENT_KEY_DOWN)
    {
        switch (e.key.key)
        {
        case SDLK_S:
        case SDLK_DOWN:
            app.gCamera.y = std::min(
                static_cast<float>(constants::kLevelHeight - constants::kScreenHeight),
                app.gCamera.y + 10);
            break;
        case SDLK_D:
        case SDLK_RIGHT:
            app.gCamera.x = std::min(
                static_cast<float>(constants::kLevelWidth - constants::kScreenWidth),
                app.gCamera.x + 10);
            break;
        case SDLK_W:
        case SDLK_UP:
            app.gCamera.y = std::max(0.f, app.gCamera.y - 10);
            break;
        case SDLK_A:
        case SDLK_LEFT:
            app.gCamera.x = std::max(0.f, app.gCamera.x - 10);
            break;
        case SDLK_ESCAPE:
            setNextState(app, ExitState::get());
            break;
        case SDLK_RETURN:
            mShowMapTexture = !mShowMapTexture;
            break;
        default:
            break;
        }
    }
}

void MainState::update(AppState &app)
{
    const std::uint64_t elapsedNs = mTimer.getTicksNS();
    mFrameCount = static_cast<std::size_t>(elapsedNs / kFrameDurationNs) % mFrames.size();

    if (mSelectionJustCompleted)
    {
        // Keep both stars selected for the first rendered frame.
        mSelectionJustCompleted = false;
    }
    else if (mSelectionFramesRemaining > 0)
    {
        --mSelectionFramesRemaining;

        if (mSelectionFramesRemaining == 0)
        {
            mSelectedId1.reset();
            mSelectedId2.reset();
        }
    }

    double t = lerp(mTimer.getTicksNS(), mCurrentColor);
    if (t == 1.0)
    {
        app.hasEndedOnce = true;
        setNextState(app, IndexState::get());
    }
}

double MainState::lerp(std::uint64_t elapsedNs, colorRGB &currentColor)
{
    const double t = std::clamp(
        static_cast<double>(elapsedNs) / static_cast<double>(mDurationNs),
        0.0,
        1.0);

    currentColor.r =
        static_cast<uint8_t>((1 - t) * mBgColor.r + t * mTargetBgColor.r);
    currentColor.g =
        static_cast<uint8_t>((1 - t) * mBgColor.g + t * mTargetBgColor.g);
    currentColor.b =
        static_cast<uint8_t>((1 - t) * mBgColor.b + t * mTargetBgColor.b);

    return t;
}

void MainState::render(AppState &app)
{
    constexpr float kStarScale = 0.5f;

    SDL_SetRenderDrawColor(app.gRenderer, mCurrentColor.r, mCurrentColor.g, mCurrentColor.b, 255);
    SDL_RenderClear(app.gRenderer);

    if (!mShowMapTexture)
    {
        const float timeSeconds = mTimer.getTicksNS() / 1'000'000'000.0f;

        const std::array<float, 8> alphas{{
            127 * (1 + std::cos(timeSeconds * 2.0f * std::numbers::pi_v<float> / 6.0f)),
            127 * (1 + std::cos(timeSeconds * 2.0f * std::numbers::pi_v<float> / 10.0f + 7)),
            64 * (1 + std::cos(timeSeconds * 2.0f * std::numbers::pi_v<float> / 7.0f + 12)),
            64 * (1 + std::cos(timeSeconds * 2.0f * std::numbers::pi_v<float> / 50.0f + 345)),
            96 * (1 + std::cos(timeSeconds * 2.0f * std::numbers::pi_v<float> / 4.5f + 1.7f)),
            110 * (1 + std::cos(timeSeconds * 2.0f * std::numbers::pi_v<float> / 13.0f + 4.2f)),
            72 * (1 + std::cos(timeSeconds * 2.0f * std::numbers::pi_v<float> / 8.5f + 9.4f)),
            120 * (1 + std::cos(timeSeconds * 2.0f * std::numbers::pi_v<float> / 21.0f + 2.6f)),
        }};

        // edges
        SDL_SetRenderDrawColor(
            app.gRenderer,
            255,
            255,
            255,
            SDL_ALPHA_OPAQUE);

        for (std::size_t first = 0; first < mStars.size(); ++first)
        {
            for (std::size_t second = first + 1; second < mStars.size(); ++second)
            {
                const auto firstId = static_cast<std::uint8_t>(first);
                const auto secondId = static_cast<std::uint8_t>(second);

                if (!mVisibleEdges.contains(makeEdgeId(firstId, secondId)))
                {
                    continue;
                }

                const StarSprite &firstStar = mStars[first];
                const StarSprite &secondStar = mStars[second];
                const float firstSize = firstStar.size * kStarScale;
                const float secondSize = secondStar.size * kStarScale;

                SDL_RenderLine(
                    app.gRenderer,
                    firstStar.x - app.gCamera.x + firstSize / 2.f,
                    firstStar.y - app.gCamera.y + firstSize / 2.f,
                    secondStar.x - app.gCamera.x + secondSize / 2.f,
                    secondStar.y - app.gCamera.y + secondSize / 2.f);
            }
        }

        for (const auto &star : mStars)
        {
            const std::size_t frameIndex =
                (mFrameCount + star.frameOffset) % mFrames.size();

            SDL_FRect &frame = mFrames[frameIndex];

            LButton &button = mClickableStars[star.id];

            const bool isSelected =
                (mSelectedId1 && *mSelectedId1 == star.id) ||
                (mSelectedId2 && *mSelectedId2 == star.id);

            if (isSelected)
            {
                button.setColor(255, 165, 0);
            }
            else
            {
                button.setColor(255, 255, 255);
            }

            button.setAlpha(static_cast<std::uint8_t>(
                alphas[star.alphaOffset % alphas.size()]));

            button.render(
                app,
                star.x - app.gCamera.x + wobble(),
                star.y - app.gCamera.y + wobble(),
                &frame,
                star.size * kStarScale,
                star.size * kStarScale);
        }

        // center star
        constexpr float centerStarSize = 70.0f;

        SDL_FRect &centerFrame = mFrames[mFrameCount];

        const float centerX =
            constants::kLevelWidth / 2.0f -
            app.gCamera.x -
            centerStarSize / 2.0f;

        const float centerY =
            constants::kLevelHeight / 2.0f -
            app.gCamera.y -
            centerStarSize / 2.0f;

        mCenterStarTexture.setAlpha(SDL_ALPHA_OPAQUE);
        mCenterStarTexture.render(
            app,
            centerX,
            centerY,
            &centerFrame,
            centerStarSize,
            centerStarSize);
    }
    else
    {
        mMapTexture.render(
            app,
            0.f,
            0.f,
            nullptr,
            static_cast<float>(constants::kScreenWidth),
            static_cast<float>(constants::kScreenHeight));
    }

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
