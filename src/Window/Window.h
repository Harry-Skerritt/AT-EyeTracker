//
// Created by Harry Skerritt on 19/10/2026.
//

#ifndef WINDOW_H
#define WINDOW_H

#include "../types.h"
#include "SDL3/SDL_events.h"
#include "SDL3/SDL_video.h"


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

    SDL_Window* GetSDLWindow() const { return m_window; }
    SDL_GLContext GetGLContext() const { return m_context; }

protected:
    const char* m_title;
    SDL_Window* m_window = nullptr;
    SDL_GLContext m_context = nullptr;
    bool m_is_open = false;

};



#endif //WINDOW_H
