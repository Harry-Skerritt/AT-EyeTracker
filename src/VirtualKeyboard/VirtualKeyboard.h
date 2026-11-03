//
// Created by Harry Skerritt on 22/10/2026.
//

#ifndef VIRTUALKEYBOARD_H
#define VIRTUALKEYBOARD_H

#include <SDL3/SDL_keyboard.h>

#if defined(__APPLE__)
#include <CoreGraphics/CoreGraphics.h>
#endif

class VirtualKeyboard {
public:
    [[deprecated]]
    static void TypeCharacter(char character);

    static void TypeKeycode(SDL_Keycode keycode);

    static bool TrackingHotKeyPressed();
    static bool OverlayHotKeyPressed();

#if defined(__APPLE__)
    static CGKeyCode SDLKeyToCGKeyCode(SDL_Keycode keycode);
#endif
};

#endif //VIRTUALKEYBOARD_H
