//
// Created by Harry Skerritt on 19/10/2026.
//

#include "Window.h"

Window::Window(const char *title, const Vector2Int size, const bool use_open_gl, const bool is_sub_window, const bool transparent) {
    m_is_transparent = transparent;

    if (is_sub_window && use_open_gl) {
        SDL_GL_SetAttribute(SDL_GL_SHARE_WITH_CURRENT_CONTEXT, 1);
    }

    SDL_WindowFlags window_flags = SDL_WINDOW_INPUT_FOCUS | SDL_WINDOW_HIGH_PIXEL_DENSITY;
    if (use_open_gl) {
        window_flags |= SDL_WINDOW_OPENGL;
    }

    if (m_is_transparent) {
        window_flags |=
            SDL_WINDOW_TRANSPARENT |
            SDL_WINDOW_BORDERLESS |
            SDL_WINDOW_ALWAYS_ON_TOP |
            SDL_WINDOW_NOT_FOCUSABLE;
    }

    m_window = SDL_CreateWindow(title, size.x, size.y, window_flags);
    if (!m_window) {
        SDL_Log("Error: SDL_CreateWindow Failed: %s", SDL_GetError());
        SDL_Quit();
        throw std::runtime_error("Failed to create window.");
    }

    m_title = title;
    m_is_sub_window = is_sub_window;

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

#ifdef DEBUG_MODE
    std::cout << "Window '" << title << "' created successfully." << std::endl;
#endif

    // OpenGL Context Setup
    if (use_open_gl) {
        m_context = SDL_GL_CreateContext(m_window);
        if (!m_context) {
            SDL_Log("Error: SDL_GL_CreateContext Failed: %s", SDL_GetError());
            SDL_DestroyWindow(m_window);
            SDL_Quit();
            throw std::runtime_error("Failed to create OpenGL context.");
        }

        SDL_GL_MakeCurrent(m_window, m_context);
        SDL_GL_SetSwapInterval(1);

#ifdef DEBUG_MODE
        std::cout << "Window '" << title << "' OpenGL Context created successfully." << std::endl;
#endif

        // ImGui Setup
        IMGUI_CHECKVERSION();
        m_imgui_context = ImGui::CreateContext();
        ImGui::SetCurrentContext(m_imgui_context);

        if (ImGui::GetCurrentContext() == nullptr) {
            throw std::runtime_error("Failed to create ImGui context.");
        }

        m_imgui_io = &ImGui::GetIO();
        (void)m_imgui_io;
        if (transparent) {
            m_imgui_io->ConfigFlags |= ImGuiConfigFlags_NoMouse | ImGuiConfigFlags_NoKeyboard | ImGuiConfigFlags_NoMouseCursorChange;
        } else {
            m_imgui_io->ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
        }

        ImGui::StyleColorsDark();

        // Load Custom Fonts Todo: Move this
        m_maple_sans = m_imgui_io->Fonts->AddFontFromFileTTF(
            "assets/maple-mono.ttf", 60.0f, nullptr, m_imgui_io->Fonts->GetGlyphRangesDefault()
        );
        IM_ASSERT(m_maple_sans != nullptr);

        m_ui_font = m_imgui_io->Fonts->AddFontFromFileTTF(
            "assets/Inter_18pt-Regular.ttf", 18.0f, nullptr, m_imgui_io->Fonts->GetGlyphRangesDefault()
        );
        IM_ASSERT(m_ui_font != nullptr);
        m_imgui_io->FontDefault = m_ui_font;

        ImGui_ImplSDL3_InitForOpenGL(m_window, m_context);
        ImGui_ImplOpenGL3_Init("#version 330");
    }

    m_is_open = true;
}

SDL_WindowID Window::GetWindowID() const {
    if (m_window != nullptr) return SDL_GetWindowID(m_window);
    return 0;
}

void Window::CloseWindow() {
    if (!m_is_open) return;
    m_is_open = false;

    if (m_context) {
        if (m_imgui_context) {
            ImGui::SetCurrentContext(m_imgui_context);
        }

        ImGui_ImplOpenGL3_Shutdown();
        ImGui_ImplSDL3_Shutdown();

        if (m_imgui_context) {
            ImGui::DestroyContext();
            m_imgui_context = nullptr;
        }

        SDL_GL_DestroyContext(m_context);
        m_context = nullptr;
    }
    if (m_window) {
        SDL_DestroyWindow(m_window);
        m_window = nullptr;
    }
}

void Window::HandleEvent(const SDL_Event &event) {
    if (m_imgui_context != nullptr) {
        ImGui::SetCurrentContext(m_imgui_context);
        ImGui_ImplSDL3_ProcessEvent(&event);
    }

    // Check the event applies to a window
    if (event.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED ||
        event.type == SDL_EVENT_KEY_DOWN ||
        event.type == SDL_EVENT_KEY_UP ||
        event.type == SDL_EVENT_MOUSE_BUTTON_DOWN ||
        event.type == SDL_EVENT_MOUSE_BUTTON_UP
    ) {
        m_target_id = event.window.windowID;
    }
}

void Window::Update() {
    if (m_window == nullptr) return;
    SDL_UpdateWindowSurface(m_window);
}

void Window::Render() {
    if (m_window == nullptr) return; // Todo: Add a check for OpenGL Context

    SDL_GL_MakeCurrent(m_window, m_context);

    if (m_imgui_context) {
        ImGui::SetCurrentContext(m_imgui_context);
    }

    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();

    DrawUI();

    ImGui::Render();

    glViewport(0, 0,
        static_cast<int>(m_imgui_io->DisplaySize.x), static_cast<int>(m_imgui_io->DisplaySize.y));

    if (m_is_transparent) {
        glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
    } else {
        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
    }

    glClear(GL_COLOR_BUFFER_BIT);

    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

    SDL_GL_SwapWindow(m_window);
}

void Window::DrawUI() { }