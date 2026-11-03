#include <iostream>
#include <cstdlib>
#include <eyeware/beam_eye_tracker.h>
#include <SDL3/SDL.h>

#include "EyeTracker/EyeTracker.h"
#include "MainWindow/MainWindow.h"
#include "OverlayWindow/OverlayWindow.h"
#include "Tools/Graphics.h"
#include "Tools/Math.h"
#include "VirtualKeyboard/VirtualKeyboard.h"
#include "Window/Window.h"

// Global Vars
// Helpers
void LogPlatform() {
    std::string platform = "Unknown";
#if defined(_WIN32)
    platform = "Windows";
#elif defined(__APPLE__)
    platform = "Apple";
#endif

    std::cout << "Platform Detected: " << platform << std::endl;
}

// Window Helpers
bool IsNotNullAndOpen(const Window* window_ptr) {
    return (window_ptr != nullptr) && window_ptr->WindowIsOpen();
}

void UpdateAndRenderWindow(Window* window_ptr) {
    if (window_ptr && window_ptr->WindowIsOpen()) {
        window_ptr->Update();
        window_ptr->Render();
    }
}


// Eye Tracking Logic
void UpdateGaze(const EyeTracker* beam_api, const CustomTrackingListener* listener, SharedState& shared_state) {
    if (beam_api && listener) {
        if (!listener->IsReceivingData()) return;
        if (shared_state.is_tracking != listener->IsReceivingData()) {
            shared_state.is_tracking = listener->IsReceivingData();
        }

        Vector2Int gaze = listener->GetLatestGaze();
        shared_state.last_gaze = gaze;
    } else {
        shared_state.last_gaze = { -1, -1 };
    }
}

void UpdateEyeTracking(const SharedState& shared_state) {
    static int current_looking_at = -1;

    for (int i = 0; i < shared_state.trigger_boxes.size(); i++) {
        const auto& trigger_box = shared_state.trigger_boxes[i];

        if (Math::IsInside(shared_state.last_gaze, trigger_box)) {
            if (i != current_looking_at) {
                VirtualKeyboard::TypeKeycode(shared_state.key_binds.at(i));
                std::cout << "Trigger Box '" << i << "' triggered. (Key Code " << shared_state.key_binds.at(i) << ")" << std::endl;
                current_looking_at = i;
            }
        }
    }
}

int main() {
    LogPlatform();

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

    Vector2Int screen_size = ScreenHelpers::GetScreenSize();

    // Eye Tracker Init
    eyeware::beam_eye_tracker::ViewportGeometry initial_viewport;
    initial_viewport.point_00 = eyeware::beam_eye_tracker::Point(0, 0);
    initial_viewport.point_11 = eyeware::beam_eye_tracker::Point(screen_size.x, screen_size.y);

    std::unique_ptr<EyeTracker> beam_api;
    CustomTrackingListener* listener = nullptr;
    bool eye_tracking_running = false;

    try {
        beam_api = std::make_unique<EyeTracker>("Advanced Technology Eye Tracker", initial_viewport);
        beam_api->StartTracking(true);
        listener = beam_api->GetListener();

        auto ver = beam_api->GetAPI()->get_version();
        printf("SDK Version: %d.%d.%d.%d\n", ver.major, ver.minor, ver.patch, ver.build);
    } catch (const std::exception &e) {
        std::cerr << e.what() << std::endl;
        SDL_Quit();
        std::exit(EXIT_FAILURE);
    }


    // Config Setup
    FileIO::SetConfigPath("config.txt");
    AppConfig config = FileIO::LoadConfig();

    // Setup Shared State
    SharedState shared_state;
    shared_state.key_binds = config.key_binds;
    shared_state.trigger_boxes = config.trigger_boxes;

    // Window Initialiser
    std::unique_ptr<MainWindow> main_window;
    std::unique_ptr<OverlayWindow> overlay_window;

    try {
        main_window = std::make_unique<MainWindow>("OcuKey", Vector2Int{1280, 720}, &shared_state, beam_api.get());

        overlay_window = std::make_unique<OverlayWindow>("OcuKey - Overlay", screen_size, &shared_state);
        if (!shared_state.show_overlay) SDL_HideWindow(overlay_window->GetSDLWindow());
    } catch (const std::exception &e) {
        std::cerr << e.what() << std::endl;
        SDL_Quit();
        std::exit(EXIT_FAILURE);
    }



    // Main App Loop
    bool current_overlay_state = shared_state.show_overlay;
    while (IsNotNullAndOpen(main_window.get()) || IsNotNullAndOpen(overlay_window.get())) {
        // Event Polling
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (IsNotNullAndOpen(main_window.get())) main_window->HandleEvent(event);
            if (IsNotNullAndOpen(overlay_window.get())) overlay_window->HandleEvent(event);

            if (event.type == SDL_EVENT_KEY_DOWN) {
                if (event.key.key == SDLK_T) {
                    bool alt_held = (event.key.mod & SDL_KMOD_ALT) != 0;
                    bool shift_held = (event.key.mod & SDL_KMOD_SHIFT) != 0;

                    if (alt_held && shift_held) {
                        eye_tracking_running = !eye_tracking_running;
                        std::string ets = eye_tracking_running ? "On" : "Off";
                        std::cout << "ALT+T Pressed. Tracking is now: " << ets << std::endl;
                    }
                }
            }
        }

        // Overlay State
        if (current_overlay_state != shared_state.show_overlay) {
            if (shared_state.show_overlay) {
                SDL_ShowWindow(overlay_window->GetSDLWindow());
            } else {
                SDL_HideWindow(overlay_window->GetSDLWindow());
            }
            current_overlay_state = shared_state.show_overlay;
        }

        // Window Loop
        UpdateAndRenderWindow(overlay_window.get());
        UpdateAndRenderWindow(main_window.get());

        // Eye Tracking Loop
        if (eye_tracking_running) {
            UpdateGaze(beam_api.get(), listener, shared_state);
            UpdateEyeTracking(shared_state);
        }

    }

    SDL_Quit();
    return EXIT_SUCCESS;
}
