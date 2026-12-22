#include "../../include/scene/levelScene.hpp"
#include "../../include/other/global.hpp"
#include <sstream>

LevelScene::LevelScene() {
    SDL_Log("Created Level Scene!");
    std::string path = "assets/maps/test.map";
    mMapWidth = 61 * kTileSize;
    mMapHeight = 50 * kTileSize;
    mPlayerTexture.loadFromFile("assets/images/player.png");
    mTileTexture.loadFromFile("assets/images/tiles.png");
    player.setBoxSize(mPlayerTexture.getWidth(), mPlayerTexture.getHeight());
    setTiles(mTiles, mMapWidth, mMapHeight, path);
}
    
LevelScene::~LevelScene() {
    SDL_Log("Destroyed Level Scene!");
    mTiles.clear();
}

void LevelScene::enter() {
    player.setPos(8 * kTileSize, 6 * kTileSize);
    player.setVel(0, 0);
}

void LevelScene::exit() {}

bool LevelScene::handleEvent(SDL_Event& event, int& sceneIDCurr) {
    player.handleEvent(event);

    if (event.type == SDL_EVENT_KEY_DOWN && event.key.repeat == 0)
        if (event.key.key == SDLK_BACKSPACE || event.key.key == SDLK_X)
            sceneIDCurr = kMenuSceneID;

    return true;
}

void LevelScene::logic(bool& running) {
    player.logic(mTiles);
    player.setCamera(mCamera, mMapWidth, mMapHeight);
}

void LevelScene::render() {
    for (int i = 0; i < mTiles.size(); i++)
        mTiles[i].render(mCamera, mTileTexture);

    player.render(mCamera, mPlayerTexture);
}