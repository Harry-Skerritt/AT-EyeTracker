//
// Created by Harry Skerritt on 01/12/2026.
//

#include "MacHelpers.h"
#include <Cocoa/Cocoa.h>
#import <Foundation/Foundation.h>
#include <SDL3/SDL.h>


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

void SetWorkingDir() {
    NSString* resource_path = [[NSBundle mainBundle] resourcePath];
    if (resource_path) {
        [[NSFileManager defaultManager] changeCurrentDirectoryPath:resource_path];
    }
}
