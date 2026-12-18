#pragma once
#include "../../include/scene/EditScene.hpp"
#include "../../include/scene/ExitScene.hpp"
#include "../../include/scene/levelScene.hpp"
#include "../../include/scene/menuScene.hpp"
#include "../../include/scene/settingsScene.hpp"
#include <variant>

typedef std::variant<EditScene, ExitScene, LevelScene, MenuScene, SettingsScene> SceneManager;