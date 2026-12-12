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
        void handleEvent(SDL_Event&, Scene*) override;
        void logic(bool&) override;
        void render() override;
};