//
// Created by Harry Skerritt on 22/10/2026.
//

#if defined(_WIN32)
#include "VirtualKeyboard.h"
#include <windows.h>
#include <iostream>

void VirtualKeyboard::TypeKeycode(SDL_Keycode keycode) {
    const char* key_name = SDL_GetKeyName(keycode);

    if (key_name != nullptr && key_name[0] != '\0' && key_name[1] != '\0') {
        TypeCharacter(key_name[0]);
    } else {
        // Todo: Handle Special Keys
        if (keycode == SDLK_SPACE) {
            TypeCharacter(' ');
        }
        else if (keycode == SDLK_RETURN) {
            TypeCharacter('\n');
        }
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

bool VirtualKeyboard::TrackingHotKeyPressed() {
    // Todo: Implement This
    return false;
}

bool VirtualKeyboard::OverlayHotKeyPressed() {
    // Todo: Implement This
    return false;
}

#endif
