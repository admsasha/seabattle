#pragma once
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <memory>

namespace EngineTypes {
    struct SDLTextureDeleter {
        void operator()(SDL_Texture* texture) const {
            if (texture) {
                SDL_DestroyTexture(texture);
            }
        }
    };
    using TexturePtr = std::unique_ptr<SDL_Texture, SDLTextureDeleter>;

    struct SDLFontDeleter {
        void operator()(TTF_Font* font) const {
            if (font) {
                TTF_CloseFont(font);
            }
        }
    };
    using FontPtr = std::unique_ptr<TTF_Font, SDLFontDeleter>;


    enum EVENT_TYPE {
        EVENT_FINGER_DOWN,
        EVENT_FINGER_UP,
        EVENT_ON_CLICK,
        EVENT_ENTER,
        EVENT_LEAVE
    };

};