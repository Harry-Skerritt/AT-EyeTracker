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

    // Codes from WinUser.h
    switch (keycode) {
        case SDLK_0: return 0x30;
        case SDLK_1: return 0x31;
        case SDLK_2: return 0x32;
        case SDLK_3: return 0x33;
        case SDLK_4: return 0x34;
        case SDLK_5: return 0x35;
        case SDLK_6: return 0x36;
        case SDLK_7: return 0x37;
        case SDLK_8: return 0x38;
        case SDLK_9: return 0x39;

        case SDLK_A: return 0x41;
        case SDLK_B: return 0x42;
        case SDLK_C: return 0x43;
        case SDLK_D: return 0x44;
        case SDLK_E: return 0x45;
        case SDLK_F: return 0x46;
        case SDLK_G: return 0x47;
        case SDLK_H: return 0x48;
        case SDLK_I: return 0x49;
        case SDLK_J: return 0x4A;
        case SDLK_K: return 0x4B;
        case SDLK_L: return 0x4C;
        case SDLK_M: return 0x4D;
        case SDLK_N: return 0x4E;
        case SDLK_O: return 0x4F;
        case SDLK_P: return 0x50;
        case SDLK_Q: return 0x51;
        case SDLK_R: return 0x52;
        case SDLK_S: return 0x53;
        case SDLK_T: return 0x54;
        case SDLK_U: return 0x55;
        case SDLK_V: return 0x56;
        case SDLK_W: return 0x57;
        case SDLK_X: return 0x58;
        case SDLK_Y: return 0x59;
        case SDLK_Z: return 0x5A;

        case SDLK_SPACE: return VK_SPACE;
        case SDLK_RETURN: return VK_RETURN;
        case SDLK_ESCAPE: return VK_ESCAPE;
        case SDLK_BACKSPACE: return VK_BACK;

        case SDLK_TAB: return VK_TAB;
        case SDLK_F1: return VK_F1;
        case SDLK_F2: return VK_F2;
        case SDLK_F3: return VK_F3;
        case SDLK_F4: return VK_F4;
        case SDLK_F5: return VK_F5;
        case SDLK_F6: return VK_F6;
        case SDLK_F7: return VK_F7;
        case SDLK_F8: return VK_F8;
        case SDLK_F9: return VK_F9;
        case SDLK_F10: return VK_F10;
        case SDLK_F11: return VK_F11;
        case SDLK_F12: return VK_F12;

        case SDLK_UP: return VK_UP;
        case SDLK_DOWN: return VK_DOWN;
        case SDLK_LEFT: return VK_LEFT;
        case SDLK_RIGHT: return VK_RIGHT;
        default: return 0xFF;
    }
}

void VirtualKeyboard::TypeKeycode(SDL_Keycode keycode) {
    INPUT inputs[2] = {};
    ZeroMemory(&inputs, sizeof(inputs));

    WORD vk_code = SDLKeyCodeToVKCode(keycode);
    if (vk_code == 0xFF) return;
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


