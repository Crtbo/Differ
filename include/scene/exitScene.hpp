#pragma once
#include "scene.hpp"

class ExitScene : public Scene {
    public:
        ExitScene();
        ~ExitScene();
        void handleEvent(SDL_Event&, Scene*) override;
        void logic(bool&) override;
        void render() override;
};