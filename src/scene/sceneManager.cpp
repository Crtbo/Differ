#include "../../include/scene/sceneManager.hpp"
#include "../../include/other/const.hpp"

Scene& SceneManager::getScene(int sceneID) {
    switch (sceneID) {
        case kExitSceneID:
            return mExit;
            break;
        case kMenuSceneID:
            return mMenu;
            break;
        case kLevelSceneID:
            return mLevel;
            break;
        case kEditSceneID:
            return mEdit;
            break;
        case kSettingsSceneID:
            return mSettings;
            break;
        default:
            return mExit;
    }
}