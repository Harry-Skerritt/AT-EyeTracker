//
// Created by Harry Skerritt on 19/10/2026.
//

#include "Window.h"

#include <iostream>
#include <stdexcept>
#include <SDL3_image/SDL_image.h>


Window::Window(const char *title, const Vector2Int size, const bool useOpenGL) {

    SDL_WindowFlags window_flags = SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY;
    if (useOpenGL) {
        window_flags |= SDL_WINDOW_OPENGL;
    }

    m_window = SDL_CreateWindow(title, size.x, size.y, window_flags);
    if (!m_window) {
        SDL_Log("Error: SDL_CreateWindow Failed: %s", SDL_GetError());
        SDL_Quit();
        throw std::runtime_error("Failed to create window.");
    }

    m_title = title;

    // Icon
#if defined(__APPLE__)
    SDL_Surface* icon_surface = IMG_Load("assets/mac-icon.png");
#else
    SDL_Surface* icon_surface = IMG_Load("assets/icon.png");
#endif

    if (icon_surface) {
        SDL_SetWindowIcon(m_window, icon_surface);
        SDL_DestroySurface(icon_surface);
    } else {
        SDL_Log("Warning: Failed to set window icon: %s", SDL_GetError());
    }


    std::cout << "Window '" << title << "' created successfully." << std::endl;

    // OpenGL Context Setup
    if (useOpenGL) {
        m_context = SDL_GL_CreateContext(m_window);
        if (!m_context) {
            SDL_Log("Error: SDL_GL_CreateContext Failed: %s", SDL_GetError());
            SDL_DestroyWindow(m_window);
            SDL_Quit();
            throw std::runtime_error("Failed to create OpenGL context.");
        }

        SDL_GL_MakeCurrent(m_window, m_context);
        SDL_GL_SetSwapInterval(1);
        std::cout << "Window '" << title << "' OpenGL Context created successfully." << std::endl;

        // ImGui Setup
        IMGUI_CHECKVERSION();
        ImGui::CreateContext();
        if (ImGui::GetCurrentContext() == nullptr) {
            throw std::runtime_error("Failed to create ImGui context.");
        }

        m_imgui_io = &ImGui::GetIO();
        (void)m_imgui_io;
        m_imgui_io->ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

        ImGui::StyleColorsDark();

        // Load Custom Font Todo: Move this
        m_maple_sans = m_imgui_io->Fonts->AddFontFromFileTTF("assets/maple-mono.ttf", 60.0f, NULL, m_imgui_io->Fonts->GetGlyphRangesDefault());
        IM_ASSERT(m_maple_sans != NULL);

        ImGui_ImplSDL3_InitForOpenGL(m_window, m_context);
        ImGui_ImplOpenGL3_Init("#version 330");
    }

    m_is_open = true;
}


SDL_WindowID Window::GetWindowID() {
    if (m_window != nullptr) return SDL_GetWindowID(m_window);
    return 0;
}

void Window::CloseWindow() {
    if (!m_is_open) return;
    m_is_open = false;

    if (m_context) {
        ImGui_ImplOpenGL3_Shutdown();
        ImGui_ImplSDL3_Shutdown();
        ImGui::DestroyContext();

        SDL_GL_DestroyContext(m_context);
        m_context = nullptr;
    }
    if (m_window) {
        SDL_DestroyWindow(m_window);
        m_window = nullptr;
    }
}

void Window::HandleEvent(const SDL_Event &event) {
    if (m_context != nullptr) ImGui_ImplSDL3_ProcessEvent(&event);

    SDL_WindowID target_id = 0;

    // Check the event applies to a window
    if (event.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED) {
        target_id = event.window.windowID;
    }
    else if (event.type == SDL_EVENT_KEY_DOWN) {
        target_id = event.window.windowID;
    }

    // Parse the event
    if (target_id != 0 && target_id == GetWindowID()) {
        if (event.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED || event.type == SDL_EVENT_QUIT) {
            CloseWindow();
        }
    }
}

void Window::Update() {
    if (m_window == nullptr) return;
    SDL_UpdateWindowSurface(m_window);
}

void Window::Render() {
    if (m_window == nullptr) return;
}




