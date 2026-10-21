//
// Created by Harry Skerritt on 19/10/2026.
//

#ifndef WINDOW_H
#define WINDOW_H

#include "../types.h"
#include "imgui.h"
#include "backends/imgui_impl_sdl3.h"
#include "backends/imgui_impl_opengl3.h"
#include "SDL3/SDL.h"


class Window {
public:
    Window(const char* title, Vector2Int size, bool useOpenGL = false);
    virtual ~Window() = default;

    bool WindowIsOpen() const { return m_is_open; }
    void CloseWindow();
    SDL_WindowID GetWindowID();

    virtual void HandleEvent(const SDL_Event& event);

    virtual void Update();
    virtual void Render();

    [[nodiscard]] SDL_Window* GetSDLWindow() const { return m_window; }
    [[nodiscard]] SDL_GLContext GetGLContext() const { return m_context; }

protected:
    const char* m_title;
    SDL_Window* m_window = nullptr;
    SDL_GLContext m_context = nullptr;
    ImGuiIO* m_imgui_io = nullptr;
    bool m_is_open = false;

    ImFont* m_maple_sans;

};



#endif //WINDOW_H
