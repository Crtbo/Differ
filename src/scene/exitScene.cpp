#include "../../include/scene/exitScene.hpp"

ExitScene::ExitScene() {SDL_Log("Created Exit Scene!");}

ExitScene::~ExitScene() {SDL_Log("Destroyed Exit Scene!");}

void ExitScene::enter() {}

void ExitScene::exit() {}

bool ExitScene::handleEvent(SDL_Event& event, int& sceneIDCurr) {
    return true;
}

void ExitScene::logic(bool& running) {}

void ExitScene::render() {}