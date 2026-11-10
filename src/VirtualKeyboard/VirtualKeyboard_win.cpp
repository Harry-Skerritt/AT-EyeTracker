//
// Created by Harry Skerritt on 22/10/2026.
//

#if defined(_WIN32)
#include "VirtualKeyboard.h"
#include <windows.h>
#include <iostream>

#include "SDL3/SDL_system.h"
#include "SDL3/SDL_timer.h"

// Global Hotkeys
static bool tracking_pressed = false;
static bool overlay_pressed = false;

bool SDLCALL VirtualKeyboard::WindowsHotkeyHook(void *userdata, MSG *msg) {
    if (msg->message == WM_HOTKEY) {
        if (msg->wParam == 0) {
            tracking_pressed = true;
        } else if (msg->wParam == 1) {
            overlay_pressed = true;
        }
    }
    return true;
}

void VirtualKeyboard::InitialiseGlobalHotkeys() {
    RegisterHotKey(NULL, 0, MOD_SHIFT | MOD_ALT, 0x54); // ALT+SHIFT+T
    RegisterHotKey(NULL, 1, MOD_SHIFT | MOD_ALT, 0x4F); // ALT+SHIFT+O

    SDL_SetWindowsMessageHook(WindowsHotkeyHook, nullptr);
}

void VirtualKeyboard::CleanupGlobalHotkeys() {
    UnregisterHotKey(NULL, 0);
    UnregisterHotKey(NULL, 1);

    SDL_SetWindowsMessageHook(nullptr, nullptr);
}

bool VirtualKeyboard::TrackingHotKeyPressed() {
    if (tracking_pressed) {
        tracking_pressed = false;
        return true;
    }
    return false;
}

bool VirtualKeyboard::OverlayHotKeyPressed() {
    if (overlay_pressed) {
        overlay_pressed = false;
        return true;
    }
    return false;
}

// Keycode typing
WORD VirtualKeyboard::SDLKeyCodeToVKCode(SDL_Keycode keycode) {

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
    WORD vk_code = SDLKeyCodeToVKCode(keycode);
    if (vk_code == 0xFF) return;
    WORD mapped_key = MapVirtualKey(vk_code, MAPVK_VK_TO_VSC);

    INPUT inputs[2] = {};
    ZeroMemory(&inputs, sizeof(inputs));

    // Key Down
    inputs[0].type = INPUT_KEYBOARD;
    inputs[0].ki.wScan = mapped_key;
    inputs[0].ki.dwFlags = KEYEVENTF_SCANCODE;

    if (SendInput(1, &inputs[0], sizeof(INPUT)) != 1) {
        std::cout << "SendInput Key Down failed" << std::endl;
    }

    SDL_Delay(m_delay_time);

    // Key Up
    inputs[1].type = INPUT_KEYBOARD;
    inputs[1].ki.wScan = mapped_key;
    inputs[1].ki.dwFlags = KEYEVENTF_SCANCODE | KEYEVENTF_KEYUP;

    if (SendInput(1, &inputs[1], sizeof(INPUT)) != 1) {
        std::cout << "SendInput Key Up failed" << std::endl;
    }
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


#endif