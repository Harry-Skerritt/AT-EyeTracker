//
// Created by Harry Skerritt on 31/10/2026.
//

#include "OverlayWindow.h"
#include <Cocoa/Cocoa.h>
#include <SDL3/SDL.h>

void OverlayWindow::MakeClickThrough(bool update) {
    if (!m_window) return;
    void* ns_window_ptr = SDL_GetPointerProperty(SDL_GetWindowProperties(m_window), SDL_PROP_WINDOW_COCOA_WINDOW_POINTER, nullptr);
    if (ns_window_ptr) {
        NSWindow* ns_window = (__bridge NSWindow*)ns_window_ptr;
        if (!update) [ns_window setLevel:NSFloatingWindowLevel];
        [ns_window setIgnoresMouseEvents:true];
    }
}

