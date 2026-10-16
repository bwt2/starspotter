// Textures are stored in VRAM and uses GPU for calculations
// Surfaces are stored in RAM and uses CPU for calculations

/**
 * @example
 *
 *   bool loadMedia()
 *   {
 *       //File loading flag
 *       bool success{ true };
 *
 *       //Load splash image
 *       if( gPngTexture.loadFromFile( "02-textures-and-extension-libraries/loaded.png" ) == false )
 *       {
 *           SDL_Log( "Unable to load png image!\n");
 *           success = false;
 *       }
 *
 *       return success;
 *   }
 *
 *   void close()
 *   {
 *       //Clean up texture
 *       gPngTexture.destroy();
 *
 *       //Destroy window
 *       SDL_DestroyRenderer( gRenderer );
 *       gRenderer = nullptr;
 *       SDL_DestroyWindow( gWindow );
 *       gWindow = nullptr;
 *
 *       //Quit SDL subsystems
 *       SDL_Quit();
 *   }
 *
 *   //Render image on screen
 *   gPngTexture.render( 0.f, 0.f );
 *
 *   //Update screen
 *   SDL_RenderPresent( gRenderer );
 *
 */

#ifndef L_TEXTURE_HPP
#define L_TEXTURE_HPP

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <string>
#include <cstdint>

#include "core/app_state.hpp"

// lazy texture
class LTexture
{
public:
    // Symbolic constant
    static constexpr float kOriginalSize = -1.f;

    // Initializes texture variables
    LTexture();

    // Cleans up texture variables
    ~LTexture();

    // Remove copy constructor
    LTexture(const LTexture &) = delete;

    // Remove copy assignment
    LTexture &operator=(const LTexture &) = delete;

    // Remove move constructor
    LTexture(LTexture &&) = delete;

    // Remove move assignment
    LTexture &operator=(LTexture &&) = delete;

    // Loads texture from disk
    bool loadFromFile(AppState &app, std::string path);

    // Cleans up texture
    void destroy();

    // Sets opacity
    void setAlpha(std::uint8_t alpha);

    // Sets the texture color modulation
    void setColor(std::uint8_t red, std::uint8_t green, std::uint8_t blue);

    // Draws texture
    void render(AppState &app, float x, float y, SDL_FRect *clip = nullptr, float width = kOriginalSize, float height = kOriginalSize);

    // Gets texture attributes
    int getWidth() const;
    int getHeight() const;
    bool isLoaded() const;

private:
    // Contains texture data
    SDL_Texture *mTexture;

    // Texture dimensions
    int mWidth;
    int mHeight;
};

#endif
