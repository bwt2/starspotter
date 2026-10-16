#include "core/l_button.hpp"

LButton::LButton() : mTexture{nullptr},
                     mPosition{0.f, 0.f},
                     mWidth{0.f},
                     mHeight{0.f},
                     mCurrentState{LButtonState::MouseOut}
{
}

void LButton::setTexture(LTexture &texture)
{
    mTexture = &texture;
    mWidth = static_cast<float>(mTexture->getWidth());
    mHeight = static_cast<float>(mTexture->getHeight());
    mCurrentState = LButtonState::MouseOut;
}

void LButton::setAlpha(std::uint8_t alpha)
{
    if (mTexture != nullptr)
    {
        mTexture->setAlpha(alpha);
    }
}

void LButton::setColor(std::uint8_t red, std::uint8_t green, std::uint8_t blue)
{
    if (mTexture != nullptr)
    {
        mTexture->setColor(red, green, blue);
    }
}

void LButton::setPosition(float x, float y)
{
    mPosition.x = x;
    mPosition.y = y;
}

void LButton::setSize(float width, float height)
{
    mWidth = width;
    mHeight = height;
}

LButtonState LButton::getState() const
{
    return mCurrentState;
}

float LButton::getWidth() const
{
    return mWidth;
}

float LButton::getHeight() const
{
    return mHeight;
}

bool LButton::isLoaded() const
{
    return mTexture != nullptr && mTexture->isLoaded();
}

void LButton::handleEvent(const SDL_Event &e)
{
    // If mouse event happened
    if (e.type == SDL_EVENT_MOUSE_MOTION || e.type == SDL_EVENT_MOUSE_BUTTON_DOWN || e.type == SDL_EVENT_MOUSE_BUTTON_UP)
    {
        // Get mouse position
        float x = -1.f, y = -1.f;
        SDL_GetMouseState(&x, &y);

        // Check if mouse is in button
        bool inside = true;

        // Mouse is left of the button
        if (x < mPosition.x)
        {
            inside = false;
        }
        // Mouse is right of the button
        else if (x > mPosition.x + mWidth)
        {
            inside = false;
        }
        // Mouse above the button
        else if (y < mPosition.y)
        {
            inside = false;
        }
        // Mouse below the button
        else if (y > mPosition.y + mHeight)
        {
            inside = false;
        }

        // Mouse is outside button
        if (!inside)
        {
            mCurrentState = LButtonState::MouseOut;
        }
        // Mouse is inside button
        else
        {
            // Set mouse over sprite
            switch (e.type)
            {
            case SDL_EVENT_MOUSE_MOTION:
                mCurrentState = LButtonState::MouseOverMotion;
                break;

            case SDL_EVENT_MOUSE_BUTTON_DOWN:
                mCurrentState = LButtonState::MouseDown;
                break;

            case SDL_EVENT_MOUSE_BUTTON_UP:
                mCurrentState = LButtonState::MouseUp;
                break;
            }
        }
    }
}

void LButton::render(AppState &app,
                     float x,
                     float y,
                     SDL_FRect *clip,
                     float width,
                     float height)
{
    if (mTexture == nullptr)
    {
        return;
    }

    setPosition(x, y);

    if (width > 0.f)
    {
        mWidth = width;
    }
    else if (clip != nullptr)
    {
        mWidth = clip->w;
    }

    if (height > 0.f)
    {
        mHeight = height;
    }
    else if (clip != nullptr)
    {
        mHeight = clip->h;
    }

    mTexture->render(app, mPosition.x, mPosition.y, clip, mWidth, mHeight);
}
