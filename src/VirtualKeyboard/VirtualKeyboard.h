//
// Created by Harry Skerritt on 22/10/2026.
//

#ifndef VIRTUALKEYBOARD_H
#define VIRTUALKEYBOARD_H

#include <SDL3/SDL_keyboard.h>

class VirtualKeyboard {
public:
    static void TypeCharacter(char character);

    static void TypeKeycode(SDL_Keycode keycode);

    static bool TrackingHotKeyPressed();
    static bool OverlayHotKeyPressed();
};

#endif //VIRTUALKEYBOARD_H
