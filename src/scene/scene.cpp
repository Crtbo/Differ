#include "../../include/scene/scene.hpp"
#include "../../include/scene/EditScene.hpp"
#include "../../include/scene/ExitScene.hpp"
#include "../../include/scene/levelScene.hpp"
#include "../../include/scene/menuScene.hpp"
#include "../../include/scene/settingsScene.hpp"
#include "../../include/other/const.hpp"

void changeScene(Scene* currentScene, int sceneID) {  
    switch (sceneID) {
        case kExitScene:
            *currentScene = ExitScene();
            break;
        case kMenuScene:
            *currentScene = MenuScene();
            break;
        case kLevelScene:
            *currentScene = LevelScene();
            break;
        case kEditScene:
            *currentScene = EditScene();
            break;
        case kSettingsScene:
            *currentScene = SettingsScene();
            break;
        default:
            *currentScene = ExitScene();
    }
}