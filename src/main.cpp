#include "../include/other/const.hpp"
#include "../include/other/global.hpp"
#include "../include/other/timer.hpp"
#include "../include/scene/sceneManager.hpp"
#include <SDL3_image/SDL_image.h>
#include <cstdlib>
#include <ctime>
#include <string>

void initialize() {
    srand(time(nullptr));
    SDL_Init(SDL_INIT_VIDEO);
    SDL_CreateWindowAndRenderer("Differ", kScreenWidth * gScale, kScreenHeight * gScale, 0, &gWindow, &gRenderer);
    SDL_SetRenderLogicalPresentation(gRenderer, kScreenWidth, kScreenHeight, SDL_LOGICAL_PRESENTATION_LETTERBOX);
    SDL_SetRenderVSync(gRenderer, 1);
    TTF_Init();
    SDL_HideCursor();
    std::string fontPath{"assets/fonts/PixelOperator-Bold.ttf"};
    gMainFont = TTF_OpenFont(fontPath.c_str(), 14);
    gTitleFont = TTF_OpenFont(fontPath.c_str(), 36);
}

int main() {
    initialize();
    SDL_Event event;
    SDL_zero(event);
    Timer capTimer;
    SceneManager currentScene;
    int currentSceneID;
    int previousSceneID;
    bool running = true;
    currentScene.emplace<MenuScene>();
    currentSceneID = kMenuScene;
    previousSceneID = currentSceneID;
    std::visit([&](Scene& scene){scene.handleEvent(event, currentSceneID); scene.logic(running); scene.render();}, currentScene);

    int lastTick = 0;
    int currentTick = 0;
    const float capDelta = 1.f / 30;

    while (running) {
        capTimer.start();

        while (SDL_PollEvent(&event) == true) {
            if (currentScene.handleEvent(event, currentSceneID) && currentSceneID != previousSceneID) {
                switch (currentSceneID) {
                    case kExitScene:
                        currentScene.emplace<ExitScene>();
                        break;
                    case kMenuScene:
                        currentScene.emplace<MenuScene>();
                        break;
                    case kLevelScene:
                        currentScene.emplace<LevelScene>();
                        break;
                    case kEditScene:
                        currentScene.emplace<EditScene>();
                        break;
                    case kSettingsScene:
                        currentScene.emplace<SettingsScene>();
                        break;
                    default:
                        currentScene.emplace<ExitScene>();
                }

                previousSceneID = currentSceneID;
            }

            if (event.type == SDL_EVENT_QUIT || event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_ESCAPE)
                running = false;
        }

        lastTick = currentTick;
        currentTick = SDL_GetTicks();
        gDeltaTime = (currentTick - lastTick) / 1000.f;

        if (gDeltaTime > capDelta)
            gDeltaTime = capDelta;
        
        currentScene.logic(running);
        
        SDL_SetRenderDrawColor(gRenderer, 0x00, 0x00, 0x00, 0xFF);
        SDL_RenderClear(gRenderer);
        currentScene.render();
        SDL_RenderPresent(gRenderer);
        
        constexpr Uint64 nsPerFrame = 1000000000 / kScreenFps; 
        Uint64 frameNs = capTimer.getTicksNS();
        if (frameNs < nsPerFrame) SDL_DelayNS(nsPerFrame - frameNs);
    }

    TTF_CloseFont(gMainFont);
    gMainFont = nullptr;
    TTF_CloseFont(gTitleFont);
    gTitleFont = nullptr;

    SDL_DestroyRenderer(gRenderer);
    gRenderer = nullptr;
    SDL_DestroyWindow(gWindow);
    gWindow = nullptr;

    TTF_Quit();
    SDL_Quit();
    return 0;
}
