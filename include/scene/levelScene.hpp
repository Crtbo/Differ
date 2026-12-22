#pragma once
#include "scene.hpp"
#include "../engine/player.hpp"
#include "../engine/texture.hpp"
#include "../engine/tile.hpp"
#include "../other/const.hpp"
#include <vector>

class LevelScene : public Scene {
    private:
        int mMapWidth, mMapHeight;
        Texture mPlayerTexture;
        Texture mTileTexture;
        Player player;
        std::vector <Tile> mTiles;
        SDL_FRect mCamera = {0, 0, kScreenWidth, kScreenHeight};

    public:
        LevelScene();
        ~LevelScene();
        void enter() override;
        void exit() override;
        bool handleEvent(SDL_Event&, int&) override;
        void logic(bool&) override;
        void render() override;
};