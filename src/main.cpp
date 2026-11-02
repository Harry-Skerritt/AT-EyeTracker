#include <iostream>
#include <cstdlib>
#include <eyeware/beam_eye_tracker.h>
#include <SDL3/SDL.h>

#include "EyeTracker/EyeTracker.h"
#include "MainWindow/MainWindow.h"
#include "OverlayWindow/OverlayWindow.h"
#include "Tools/Graphics.h"
#include "Window/Window.h"

bool IsNotNullAndOpen(const Window* window_ptr) {
    return (window_ptr != nullptr) && window_ptr->WindowIsOpen();
}

int main() {
    std::string platform = "Unknown";
#if defined(_WIN32)
    platform = "Windows";
#elif defined(__APPLE__)
    platform = "Apple";
#endif

    std::cout << "Platform Detected: " << platform << std::endl;

    // SDL Init
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Error: SDL_Init Failed: %s", SDL_GetError());
        std::exit(EXIT_FAILURE);
    }

    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);

    // Eye Tracker Init
    eyeware::beam_eye_tracker::ViewportGeometry initial_viewport;
    initial_viewport.point_00 = eyeware::beam_eye_tracker::Point(0, 0);
    initial_viewport.point_11 = eyeware::beam_eye_tracker::Point(1920, 1080);
    auto *beam_api = new EyeTracker("Advanced Technology Eye Tracker", initial_viewport);

    try {
        beam_api->StartTracking(true);
    } catch (const std::exception &e) {
        std::cerr << e.what() << std::endl;
        std::exit(EXIT_FAILURE);
    }

    auto ver = beam_api->GetAPI()->get_version();
    printf("SDK Version: %d.%d.%d.%d\n",
       ver.major, ver.minor, ver.patch, ver.build);


    // Load Config File
    FileIO::SetConfigPath("config.txt");
    AppConfig config = FileIO::LoadConfig();

    // Setup Shared State
    SharedState shared_state;
    shared_state.key_binds = config.key_binds;
    shared_state.trigger_boxes = config.trigger_boxes;

    // Main Window Init
    std::unique_ptr<MainWindow> main_window;
    try {
        main_window = std::make_unique<MainWindow>("OcuKey", Vector2Int{1280, 720}, &shared_state, beam_api);
    } catch (const std::exception &e) {
        std::cerr << e.what() << std::endl;
        std::exit(EXIT_FAILURE);
    }

    // Overlay Window Init
    std::unique_ptr<OverlayWindow> overlay_window;
    try {
        overlay_window = std::make_unique<OverlayWindow>("OcuKey - Overlay", ScreenHelpers::GetScreenSize(), &shared_state);
        if (!shared_state.show_overlay) SDL_HideWindow(overlay_window->GetSDLWindow());
    }  catch (const std::exception &e) {
        std::cerr << e.what() << std::endl;
        std::exit(EXIT_FAILURE);
    }



    // Main App Loop
    bool current_overlay_state = shared_state.show_overlay;
    while (IsNotNullAndOpen(main_window.get()) || IsNotNullAndOpen(overlay_window.get())) {
        SDL_Event event;

        while (SDL_PollEvent(&event)) {
            if (IsNotNullAndOpen(main_window.get())) main_window->HandleEvent(event);
            if (IsNotNullAndOpen(overlay_window.get())) overlay_window->HandleEvent(event);
        }

        if (current_overlay_state != shared_state.show_overlay) {
            if (shared_state.show_overlay) {
                SDL_ShowWindow(overlay_window->GetSDLWindow());
            } else {
                SDL_HideWindow(overlay_window->GetSDLWindow());
            }
            current_overlay_state = shared_state.show_overlay;
        }

        if (IsNotNullAndOpen(main_window.get())) main_window->Update();
        if (IsNotNullAndOpen(overlay_window.get())) overlay_window->Update();

        if (IsNotNullAndOpen(main_window.get())) main_window->Render();
        if (IsNotNullAndOpen(overlay_window.get())) overlay_window->Render();

        if (beam_api && beam_api->GetListener()) {
            auto listener = beam_api->GetListener();

            if (!listener->IsReceivingData()) continue;
            if (shared_state.is_tracking != listener->IsReceivingData()) {
                shared_state.is_tracking = listener->IsReceivingData();
            }

            Vector2Int gaze = listener->GetLatestGaze();
            shared_state.last_gaze = gaze;
        } else {
            shared_state.last_gaze = { -1, -1 };
        }
    }


    delete beam_api;
    SDL_Quit();
    return EXIT_SUCCESS;
}
