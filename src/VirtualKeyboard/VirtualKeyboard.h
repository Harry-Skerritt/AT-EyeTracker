//
// Created by Harry Skerritt on 22/10/2026.
//

#ifndef VIRTUALKEYBOARD_H
#define VIRTUALKEYBOARD_H

#include <SDL3/SDL_keyboard.h>

#if defined(__APPLE__)
#include <CoreGraphics/CoreGraphics.h>
#elif defined(_WIN32)
#include <windows.h>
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
#elif defined(_WIN32)
    static WORD SDLKeyCodeToVKCode(SDL_Keycode keycode);
    static void InitialiseGlobalHotkeys();
    static void CleanupGlobalHotkeys();
    static bool SDLCALL WindowsHotkeyHook(void* userdata, MSG* msg);
#endif

private:
    static constexpr Uint32 m_delay_time = 120;
};

#endif //VIRTUALKEYBOARD_H
