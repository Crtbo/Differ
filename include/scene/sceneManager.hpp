#pragma once
#include "EditScene.hpp"
#include "ExitScene.hpp"
#include "levelScene.hpp"
#include "menuScene.hpp"
#include "settingsScene.hpp"
#include <vector>

class SceneManager {
    private:
        EditScene edit; 
        ExitScene exit; 
        LevelScene level; 
        MenuScene menu; 
        SettingsScene settings;

    public:
        Scene& getScene(int);
};
