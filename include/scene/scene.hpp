#pragma once
#include <SDL3/SDL.h>
#include "../../include/other/const.hpp"

struct Scene {
    virtual void handleEvent(SDL_Event&, Scene*) = 0;
    virtual void logic(bool&) = 0;
    virtual void render() = 0;
};

void changeScene(Scene*, int);