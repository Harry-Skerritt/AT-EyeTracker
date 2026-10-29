//
// Created by Harry Skerritt on 22/10/2026.
//

#include "VirtualKeyboard.h"
#include <windows.h>
#include <iostream>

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
