//
// Created by Harry Skerritt on 01/12/2026.
//

#include <Cocoa/Cocoa.h>
#include <SDL3/SDL.h>
#include "MacHelpers.h"

void SetMainWindowLevel(SDL_Window* window, bool overlay_shown) {
    if (!window) return;

    void* ns_window_ptr = SDL_GetPointerProperty(SDL_GetWindowProperties(window), SDL_PROP_WINDOW_COCOA_WINDOW_POINTER, nullptr);
    if (!ns_window_ptr) return;

    NSWindow* ns_window = (__bridge NSWindow*)ns_window_ptr;
    if (overlay_shown) {
      [ns_window setLevel:(NSFloatingWindowLevel + 1)];
      [ns_window orderFront:nil];
    } else {
      [ns_window setLevel:NSNormalWindowLevel];
    }
}