#include <iostream>
#include <eyeware/beam_eye_tracker.h>
#include <SDL3/SDL.h>

#include "EyeTracker/EyeTracker.h"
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
    auto main_window = std::make_unique<Window>("Advanced Technologies Eye Tracker", Vector2Int{1280, 720}, true);
    //auto second_window = std::make_unique<Window>("ATET - Secondary Window", Vector2Int{800, 600}, false);

    while (main_window->WindowIsOpen() /*|| second_window->WindowIsOpen()*/) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                if (main_window->WindowIsOpen()) main_window->CloseWindow();
                //if (second_window->WindowIsOpen()) second_window->CloseWindow();
            }

            main_window->HandleEvent(event);
            //second_window->HandleEvent(event);
        }

        // Render / update goes here
    }

    SDL_Quit();
    return 0;
}
