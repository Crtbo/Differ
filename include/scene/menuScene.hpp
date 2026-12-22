#pragma once
#include "scene.hpp"
#include "../engine/animation.hpp"
#include "../engine/texture.hpp"

class MenuScene : public Scene {
    private:
        int mCurrentPoint;
        const int kBgWidth = 237, kBgHeight = 216;
        Texture mBackGroundTexture;
        Texture mAnimTexture;
        Texture mTitleTexture;
        Texture mPointerTexture;
        Texture mCool1Texture;
        Texture mCool2Texture;
        Texture mCool3Texture;
        Texture mCool4Texture;
        Texture mTextStartTexture;
        Texture mTextEditTexture;
        Texture mTextSettingsTexture;
        Texture mTextExitTexture;
        Texture mTextCopyrightTexture;
        Animation mAnim1;
        SDL_FRect mCurrentBg;

    public:
        MenuScene();
        ~MenuScene();
        void enter() override;
        void exit() override;
        bool handleEvent(SDL_Event&, int&) override;
        void logic(bool&) override;
        void render() override;
};