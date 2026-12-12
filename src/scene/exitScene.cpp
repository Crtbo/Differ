#include "../../include/scene/exitScene.hpp"
#include "../../include/other/global.hpp"

ExitScene::ExitScene() {}

ExitScene *ExitScene::get() {
    return &sExitScene;
}

ExitScene::~ExitScene() {SDL_Log("Destroyed Exit Scene!");}

void ExitScene::handleEvent(SDL_Event &event) {}

void ExitScene::logic(bool& running) {
    running = false;
}

void ExitScene::render() {}

ExitScene ExitScene::sExitScene;