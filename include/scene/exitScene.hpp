#pragma once
#include "scene.hpp"

class ExitScene : public Scene {
    public:
        ExitScene();
        ~ExitScene();
        bool handleEvent(SDL_Event&, int&) override;
        void logic(bool&) override;
        void render() override;
};