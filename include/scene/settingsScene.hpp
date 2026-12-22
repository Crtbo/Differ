#pragma once
#include "scene.hpp"
#include "../engine/animation.hpp"
#include "../engine/texture.hpp"
#include <sstream>

class SettingsScene : public Scene {
    private:
        Texture mFaceTexture;
        Texture mCurrentTexture;
        Texture mTextResoultionTexture;
        Texture mTextInfoTexture;
        Animation mFaceAnimation;
        std::stringstream varText;

    public:
        SettingsScene();
        ~SettingsScene();
        void enter() override;
        void exit() override;
        void handleEvent(SDL_Event&, int&) override;
        void logic(bool&) override;
        void render() override;
};