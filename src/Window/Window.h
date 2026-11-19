//
// Created by Harry Skerritt on 19/10/2026.
//

#ifndef WINDOW_H
#define WINDOW_H

#include "../Tools/types.h"

#include <iostream>
#include <stdexcept>

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <SDL3/SDL_opengl.h>

#include "imgui.h"
#include "backends/imgui_impl_sdl3.h"
#include "backends/imgui_impl_opengl3.h"


class Window {
public:
    Window(const char* title, Vector2Int size,
        bool use_open_gl = false, bool is_sub_window = false,
        bool transparent = false);

    virtual ~Window() = default;

    bool WindowIsOpen() const { return m_is_open; }
    void CloseWindow();
    [[nodiscard]] SDL_WindowID GetWindowID() const;

    virtual void HandleEvent(const SDL_Event& event);

    virtual void Update();
    virtual void DrawUI();

    void Render();

    [[nodiscard]] SDL_Window* GetSDLWindow() const { return m_window; }
    [[nodiscard]] SDL_GLContext GetGLContext() const { return m_context; }

protected:
    const char* m_title;
    SDL_Window* m_window = nullptr;
    SDL_GLContext m_context = nullptr;

    ImGuiIO* m_imgui_io = nullptr;
    ImGuiContext* m_imgui_context = nullptr;

    bool m_is_open = false;
    bool m_is_sub_window = false;
    bool m_is_transparent = false;

    SDL_WindowID m_target_id = 0;

    ImFont* m_maple_sans;
    ImFont* m_ui_font;


};



#endif //WINDOW_H
