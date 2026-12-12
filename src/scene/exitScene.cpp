#include "../../include/scene/exitScene.hpp"

ExitScene::ExitScene() {SDL_Log("Created Exit Scene!");}

ExitScene::~ExitScene() {SDL_Log("Destroyed Exit Scene!");}

void ExitScene::handleEvent(SDL_Event& event, Scene* currentScene) {}

void ExitScene::logic(bool& running) {
    running = false;
}

void ExitScene::render() {}