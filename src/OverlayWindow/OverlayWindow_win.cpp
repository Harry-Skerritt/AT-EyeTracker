//
// Created by Harry Skerritt on 31/10/2026.
//

#include "OverlayWindow.h"
#include <SDL3/SDL.h>

void OverlayWindow::MakeClickThrough(bool update) {
    if (!m_window) return;

    HWND hwnd = (HWND)SDL_GetPointerProperty(
        SDL_GetWindowProperties(m_window),
        SDL_PROP_WINDOW_WIN32_HWND_POINTER,
        nullptr);

    if (hwnd) {
        LONG_PTR ex_style = GetWindowLongPtr(hwnd, GWL_EXSTYLE);
        SetWindowLongPtr(hwnd, GWL_EXSTYLE, ex_style | WS_EX_LAYERED | WS_EX_TRANSPARENT);
    }
}

