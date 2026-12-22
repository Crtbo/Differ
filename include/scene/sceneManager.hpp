#pragma once
#include "EditScene.hpp"
#include "ExitScene.hpp"
#include "levelScene.hpp"
#include "menuScene.hpp"
#include "settingsScene.hpp"
#include <vector>

class SceneManager {
    private:
        EditScene mEdit; 
        ExitScene mExit; 
        LevelScene mLevel; 
        MenuScene mMenu; 
        SettingsScene mSettings;

    public:
        Scene& getScene(int);
};
