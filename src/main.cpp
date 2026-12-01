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

#if defined(__APPLE__)
#include "MacHelpers/MacHelpers.h"
#endif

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

// Todo: Make it so that the OcuKey window can be interacted with when the overlay is shown
// Done ^ Todo: Test On Windows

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
#ifdef DEBUG_MODE
                std::cout << "Trigger Box '" << i << "' triggered. (Key Code " << shared_state.key_binds.at(i) << ")" << std::endl;
#endif
                current_looking_at = i;
            }
        }
    }
}

int main() {
#ifdef DEBUG_MODE
    LogPlatform();
#endif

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

    try {
        beam_api = std::make_unique<EyeTracker>("Advanced Technology Eye Tracker", initial_viewport);
        beam_api->StartTracking(true);
        listener = beam_api->GetListener();

#ifdef DEBUG_MODE
        auto ver = beam_api->GetAPI()->get_version();
        printf("SDK Version: %d.%d.%d.%d\n", ver.major, ver.minor, ver.patch, ver.build);
#endif
    } catch (const std::exception &e) {
        std::cerr << e.what() << std::endl;
        SDL_Quit();
        std::exit(EXIT_FAILURE);
    }


    // Config Setup
    FileIO::SetConfigPath("assets/default_config.okc");
    AppConfig config = FileIO::LoadConfig();

    // Setup Shared State
    SharedState shared_state;
    shared_state.key_binds = config.key_binds;
    shared_state.trigger_boxes = config.trigger_boxes;
    shared_state.can_edit = config.can_edit;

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

    // Register Global Hotkeys (Windows Only)
#if defined(_WIN32)
    VirtualKeyboard::InitialiseGlobalHotkeys();
#endif


    static bool curr_overlay = false;

    // Main App Loop
    while (IsNotNullAndOpen(main_window.get()) || IsNotNullAndOpen(overlay_window.get())) {
        // Event Polling
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                shared_state.quit_requested = true;
                continue;
            }

            if (IsNotNullAndOpen(main_window.get())) main_window->HandleEvent(event);
            //if (IsNotNullAndOpen(overlay_window.get())) overlay_window->HandleEvent(event);
        }

        if (VirtualKeyboard::TrackingHotKeyPressed()) {
            shared_state.eye_tracking_running = !shared_state.eye_tracking_running;
            std::string ets = shared_state.eye_tracking_running ? "On" : "Off";
#ifdef DEBUG_MODE
            std::cout << "ALT+T Pressed. Tracking is now: " << ets << std::endl;
#endif
        }

        // Overlay State
        if (VirtualKeyboard::OverlayHotKeyPressed()) {
            shared_state.show_overlay = !shared_state.show_overlay;
            std::string os = shared_state.show_overlay ? "On" : "Off";
#ifdef DEBUG_MODE
            std::cout << "ALT+O Pressed. Overlay is now: " << os << std::endl;
#endif
        }

        if (curr_overlay != shared_state.show_overlay) {
            if (shared_state.show_overlay) {
                SDL_ShowWindow(overlay_window->GetSDLWindow());
#if defined(__APPLE__)
                SetMainWindowLevel(main_window->GetSDLWindow(), true);
#else
                SDL_RaiseWindow(main_window->GetSDLWindow());
#endif
            } else {
                SDL_HideWindow(overlay_window->GetSDLWindow());
#if defined(__APPLE__)
                SetMainWindowLevel(main_window->GetSDLWindow(), false);
#endif
            }
            curr_overlay = shared_state.show_overlay;
        }

        // Window Loop
        if (shared_state.show_overlay) UpdateAndRenderWindow(overlay_window.get());
        UpdateAndRenderWindow(main_window.get());

        // Eye Tracking Loop
        UpdateGaze(beam_api.get(), listener, shared_state);
        if (shared_state.eye_tracking_running) {
            UpdateEyeTracking(shared_state);
        }

        if (shared_state.quit_requested) {
            shared_state.quit_requested = false;
            if (shared_state.unsaved) {
                shared_state.open_save_modal = true;
                shared_state.pending_quit = true;
            } else {
                if (main_window && main_window->WindowIsOpen()) main_window->CloseWindow();
                if (overlay_window && overlay_window->WindowIsOpen()) overlay_window->CloseWindow();
                break;
            }
        }
    }


    // Un-Register Global Hotkeys (Windows Only)
#if defined(_WIN32)
    VirtualKeyboard::CleanupGlobalHotkeys();
#endif

    SDL_Quit();
    return EXIT_SUCCESS;
}