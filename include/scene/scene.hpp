#pragma once
#include <SDL3/SDL.h>
#include "../../include/other/const.hpp"

class Scene {
    public:
        virtual void enter() = 0;
        virtual void exit() = 0;
        virtual bool handleEvent(SDL_Event&, int&) = 0;
        virtual void logic(bool&) = 0;
        virtual void render() = 0;
};