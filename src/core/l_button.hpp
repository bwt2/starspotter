#ifndef L_BUTTON_HPP
#define L_BUTTON_HPP

#include <SDL3/SDL.h>

#include "core/l_texture.hpp"

enum class LButtonState
{
    MouseOut = 0,
    MouseOverMotion = 1,
    MouseDown = 2,
    MouseUp = 3
};

class LButton
{
public:
    // Initializes internal variables
    LButton();

    ~LButton() = default;

    LButton(const LButton &) = delete;
    LButton &operator=(const LButton &) = delete;

    // Assigns a texture owned by another object
    void setTexture(LTexture &texture);
    void setAlpha(std::uint8_t alpha);
    void setColor(std::uint8_t red, std::uint8_t green, std::uint8_t blue);

    // Sets top left position
    void setPosition(float x, float y);

    void setSize(float width, float height);

    // Handles mouse event
    void handleEvent(const SDL_Event &e);

    LButtonState getState() const;

    float getWidth() const;
    float getHeight() const;
    bool isLoaded() const;

    // Shows the button and updates its clickable bounds
    void render(AppState &app,
                float x,
                float y,
                SDL_FRect *clip = nullptr,
                float width = LTexture::kOriginalSize,
                float height = LTexture::kOriginalSize);

private:
    LTexture *mTexture;

    // Top left position
    SDL_FPoint mPosition;

    float mWidth;
    float mHeight;

    // Currently used global sprite
    LButtonState mCurrentState;
};

#endif
