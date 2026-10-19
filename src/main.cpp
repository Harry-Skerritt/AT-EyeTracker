#include <iostream>
#include <eyeware/beam_eye_tracker.h>
#include <SDL3/SDL.h>

#include "EyeTracker/EyeTracker.h"
#include "MainWindow/MainWindow.h"
#include "Window/Window.h"

int main() {
    // SDL
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Error: SDL_Init Failed: %s", SDL_GetError());
        return -1;
    }

    // Eye Tracker Init
    auto *beam_api = new EyeTracker("MyImmersiveGame", {1, 1, 1, 1});

    auto ver = beam_api->GetAPI()->get_version();
    printf("SDK Version: %d.%d.%d.%d\n",
        ver.major, ver.minor, ver.patch, ver.build);

    // Window Init
    auto main_window = std::make_unique<MainWindow>("Advanced Technologies Eye Tracker", Vector2Int{1280, 720});

    while (main_window->WindowIsOpen()) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            main_window->HandleEvent(event);
        }

        main_window->Update();
        main_window->Render();
    }

    SDL_Quit();
    return 0;
}
