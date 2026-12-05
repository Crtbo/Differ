#pragma once
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <string>

class Texture {
    private:
        SDL_Texture *mTexture;
        int mWidth;
        int mHeight;

    public:
        Texture();
        Texture(Texture&&);
        ~Texture();
        bool loadFromFile(std::string);
        bool loadFromRenderedText(std::string, SDL_Color, TTF_Font *);
        void render(float, float, SDL_FRect *clip = nullptr, SDL_FlipMode flipMode = SDL_FLIP_NONE);
        int getWidth();
        int getHeight();
        bool isLoaded();
};