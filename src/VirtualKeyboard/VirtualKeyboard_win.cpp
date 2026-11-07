//
// Created by Harry Skerritt on 22/10/2026.
//

#if defined(_WIN32)
#include "VirtualKeyboard.h"
#include <windows.h>
#include <iostream>

#include "SDL3/SDL_timer.h"

// Untested
WORD VirtualKeyboard::SDLKeyCodeToVKCode(SDL_Keycode keycode) {
    SDL_Scancode scancode = SDL_GetScancodeFromKey(keycode, SDL_KMOD_NONE);

    WORD code;

    if (keycode >= SDLK_A && keycode <= SDLK_Z) {
        code = (keycode - SDLK_A) + 'A';
    } else if (keycode >= SDLK_0 && keycode <= SDLK_9) {
        code = (keycode - SDLK_0) + '0';
    } else {
        switch (keycode) {
            case SDLK_SPACE: code = VK_SPACE; break;
            case SDLK_RETURN: code = VK_RETURN; break;
            case SDLK_ESCAPE: code = VK_ESCAPE; break;
            case SDLK_BACKSPACE: code = VK_BACK; break;

            case SDLK_TAB: code = VK_TAB; break;
            case SDLK_F1: code = VK_F1; break;
            case SDLK_F2: code = VK_F2; break;
            case SDLK_F3: code = VK_F3; break;
            case SDLK_F4: code = VK_F4; break;
            case SDLK_F5: code = VK_F5; break;
            case SDLK_F6: code = VK_F6; break;
            case SDLK_F7: code = VK_F7; break;
            case SDLK_F8: code = VK_F8; break;
            case SDLK_F9: code = VK_F9; break;
            case SDLK_F10: code = VK_F10; break;
            case SDLK_F11: code = VK_F11; break;
            case SDLK_F12: code = VK_F12; break;

            case SDLK_UP: code = VK_UP; break;
            case SDLK_DOWN: code = VK_DOWN; break;
            case SDLK_LEFT: code = VK_LEFT; break;
            case SDLK_RIGHT: code = VK_RIGHT; break;
            default: code = 0xFF;
        }
    }

    return code;
}

void VirtualKeyboard::TypeKeycode(SDL_Keycode keycode) {
    INPUT inputs[2] = {};
    ZeroMemory(&inputs, sizeof(inputs));

    WORD vk_code = SDLKeyCodeToVKCode(keycode);
    WORD mapped_key = MapVirtualKey(vk_code, MAPVK_VK_TO_VSC);

    // Key Down
    inputs[0].ki.wScan = mapped_key;
    inputs[0].ki.dwFlags = KEYEVENTF_SCANCODE;

    INPUT input_down = inputs[0];
    UINT down_size = SendInput(sizeof(input_down), &input_down, sizeof(INPUT));
    if (down_size != sizeof(input_down)) std::cout << "SendInput Key Down failed" << std::endl;

    SDL_Delay(m_delay_time);

    // Key Up
    inputs[1].ki.wScan = mapped_key;
    inputs[1].ki.dwFlags = KEYEVENTF_SCANCODE | KEYEVENTF_KEYUP;

    INPUT input_up = inputs[1];
    UINT up_size = SendInput(sizeof(input_up), &input_up, sizeof(INPUT));
    if (up_size != sizeof(input_up)) std::cout << "SendInput Key Up failed" << std::endl;
}

void VirtualKeyboard::TypeCharacter(char character) {
    INPUT inputs[2] = {};
    ZeroMemory(inputs, sizeof(inputs));

    inputs[0].type = INPUT_KEYBOARD;
    inputs[0].ki.wVk = static_cast<unsigned char>(character);

    inputs[1].type = INPUT_KEYBOARD;
    inputs[1].ki.wVk = static_cast<unsigned char>(character);
    inputs[1].ki.dwFlags = KEYEVENTF_KEYUP;

    UINT uSent = SendInput(ARRAYSIZE(inputs), inputs, sizeof(INPUT));
    if (uSent != ARRAYSIZE(inputs)) std::cout << "SendInput failed" << std::endl;
}

bool VirtualKeyboard::TrackingHotKeyPressed() {
    bool alt_pressed = (GetAsyncKeyState(VK_MENU) & 0x8000) != 0;
    bool shift_pressed = (GetAsyncKeyState(VK_SHIFT) & 0x8000) != 0;
    bool t_pressed = (GetAsyncKeyState('T') & 0x8000) != 0;

    bool currently_held = alt_pressed && shift_pressed && t_pressed;

    static bool was_pressed = false;
    if (currently_held && !was_pressed) {
        was_pressed = true;
        return true;
    }

    if (!currently_held) {
        was_pressed = false;
    }
    return false;
}

bool VirtualKeyboard::OverlayHotKeyPressed() {
    bool alt_pressed = (GetAsyncKeyState(VK_MENU) & 0x8000) != 0;
    bool shift_pressed = (GetAsyncKeyState(VK_SHIFT) & 0x8000) != 0;
    bool o_pressed = (GetAsyncKeyState('O') & 0x8000) != 0;

    bool currently_held = alt_pressed && shift_pressed && o_pressed;

    static bool was_pressed = false;
    if (currently_held && !was_pressed) {
        was_pressed = true;
        return true;
    }

    if (!currently_held) {
        was_pressed = false;
    }
    return false;
}

#endif
