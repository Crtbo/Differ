#include "../../include/scene/sceneManager.hpp"
#include "../../include/other/const.hpp"

Scene& SceneManager::getScene(int sceneID) {
    switch (sceneID) {
        case kExitSceneID:
            return exit;
            break;
        case kMenuSceneID:
            return menu;
            break;
        case kLevelSceneID:
            return level;
            break;
        case kEditSceneID:
            return edit;
            break;
        case kSettingsSceneID:
            return settings;
            break;
        default:
            return exit;
    }
}