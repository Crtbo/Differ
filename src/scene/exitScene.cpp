#include "../../include/scene/exitScene.hpp"

ExitScene::ExitScene() {SDL_Log("Created Exit Scene!");}

ExitScene::~ExitScene() {SDL_Log("Destroyed Exit Scene!");}

bool ExitScene::handleEvent(SDL_Event& event, int& currentSceneID) {
    return true;
}

void ExitScene::logic(bool& running) {
    running = false;
}

void ExitScene::render() {}