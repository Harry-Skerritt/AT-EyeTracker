//
// Created by Harry Skerritt on 22/10/2026.
//

#if defined(__APPLE__)
#include <iostream>
#include "VirtualKeyboard.h"
#include <CoreGraphics/CoreGraphics.h>
#include <Carbon/Carbon.h>
#include "SDL3/SDL_timer.h"

CGKeyCode VirtualKeyboard::SDLKeyToCGKeyCode(const SDL_Keycode keycode) {
    SDL_Scancode scancode = SDL_GetScancodeFromKey(keycode, SDL_KMOD_NONE);

    switch (scancode) {
        case SDL_SCANCODE_A: return kVK_ANSI_A;
        case SDL_SCANCODE_B: return kVK_ANSI_B;
        case SDL_SCANCODE_C: return kVK_ANSI_C;
        case SDL_SCANCODE_D: return kVK_ANSI_D;
        case SDL_SCANCODE_E: return kVK_ANSI_E;
        case SDL_SCANCODE_F: return kVK_ANSI_F;
        case SDL_SCANCODE_G: return kVK_ANSI_G;
        case SDL_SCANCODE_H: return kVK_ANSI_H;
        case SDL_SCANCODE_I: return kVK_ANSI_I;
        case SDL_SCANCODE_J: return kVK_ANSI_J;
        case SDL_SCANCODE_K: return kVK_ANSI_K;
        case SDL_SCANCODE_L: return kVK_ANSI_L;
        case SDL_SCANCODE_M: return kVK_ANSI_M;
        case SDL_SCANCODE_N: return kVK_ANSI_N;
        case SDL_SCANCODE_O: return kVK_ANSI_O;
        case SDL_SCANCODE_P: return kVK_ANSI_P;
        case SDL_SCANCODE_Q: return kVK_ANSI_Q;
        case SDL_SCANCODE_R: return kVK_ANSI_R;
        case SDL_SCANCODE_S: return kVK_ANSI_S;
        case SDL_SCANCODE_T: return kVK_ANSI_T;
        case SDL_SCANCODE_U: return kVK_ANSI_U;
        case SDL_SCANCODE_V: return kVK_ANSI_V;
        case SDL_SCANCODE_W: return kVK_ANSI_W;
        case SDL_SCANCODE_X: return kVK_ANSI_X;
        case SDL_SCANCODE_Y: return kVK_ANSI_Y;
        case SDL_SCANCODE_Z: return kVK_ANSI_Z;

        case SDL_SCANCODE_0: return kVK_ANSI_0;
        case SDL_SCANCODE_1: return kVK_ANSI_1;
        case SDL_SCANCODE_2: return kVK_ANSI_2;
        case SDL_SCANCODE_3: return kVK_ANSI_3;
        case SDL_SCANCODE_4: return kVK_ANSI_4;
        case SDL_SCANCODE_5: return kVK_ANSI_5;
        case SDL_SCANCODE_6: return kVK_ANSI_6;
        case SDL_SCANCODE_7: return kVK_ANSI_7;
        case SDL_SCANCODE_8: return kVK_ANSI_8;
        case SDL_SCANCODE_9: return kVK_ANSI_9;

        case SDL_SCANCODE_SPACE: return kVK_Space;
        case SDL_SCANCODE_RETURN: return kVK_Return;
        case SDL_SCANCODE_ESCAPE: return kVK_Escape;
        case SDL_SCANCODE_BACKSPACE: return kVK_Delete;
        case SDL_SCANCODE_TAB: return kVK_Tab;

        case SDL_SCANCODE_F1: return kVK_F1;
        case SDL_SCANCODE_F2: return kVK_F2;
        case SDL_SCANCODE_F3: return kVK_F3;
        case SDL_SCANCODE_F4: return kVK_F4;
        case SDL_SCANCODE_F5: return kVK_F5;
        case SDL_SCANCODE_F6: return kVK_F6;
        case SDL_SCANCODE_F7: return kVK_F7;
        case SDL_SCANCODE_F8: return kVK_F8;
        case SDL_SCANCODE_F9: return kVK_F9;
        case SDL_SCANCODE_F10: return kVK_F10;
        case SDL_SCANCODE_F11: return kVK_F11;
        case SDL_SCANCODE_F12: return kVK_F12;

        case SDL_SCANCODE_UP: return kVK_UpArrow;
        case SDL_SCANCODE_DOWN: return kVK_DownArrow;
        case SDL_SCANCODE_LEFT: return kVK_LeftArrow;
        case SDL_SCANCODE_RIGHT: return kVK_RightArrow;

        default: return 0xFFFF;
    }
}


void VirtualKeyboard::TypeKeycode(SDL_Keycode keycode) {

    CGKeyCode virtual_key = SDLKeyToCGKeyCode(keycode);

    // Create Keyboard Events
    CGEventRef key_down_event = CGEventCreateKeyboardEvent(nullptr, virtual_key, true);
    CGEventRef key_up_event = CGEventCreateKeyboardEvent(nullptr, virtual_key, false);

    // Send the event
    CGEventPost(kCGHIDEventTap, key_down_event);
    SDL_Delay(m_delay_time);
    CGEventPost(kCGHIDEventTap, key_up_event);

    // Release everything
    CFRelease(key_down_event);
    CFRelease(key_up_event);
}


void VirtualKeyboard::TypeCharacter(char character) {
    // Create the event source
    CGEventSourceRef source_ref = CGEventSourceCreate(kCGEventSourceStateHIDSystemState);

    // Get character & length
    const UniChar uni_char = static_cast<UniChar>(character);
    const auto uni_char_count = 1; //static_cast<UniCharCount>(uni_char);


    // Create Keyboard Events
    CGEventRef key_down_event = CGEventCreateKeyboardEvent(source_ref, 0, true);
    CGEventRef key_up_event = CGEventCreateKeyboardEvent(source_ref, 0, false);

    // Set the events to the right character
    CGEventKeyboardSetUnicodeString(key_down_event, uni_char_count, &uni_char);
    CGEventKeyboardSetUnicodeString(key_up_event, uni_char_count, &uni_char);

    // Send the event
    CGEventPost(kCGHIDEventTap, key_down_event);
    SDL_Delay(120);
    CGEventPost(kCGHIDEventTap, key_up_event);

    // Release everything
    CFRelease(key_down_event);
    CFRelease(key_up_event);
    CFRelease(source_ref);
}


bool VirtualKeyboard::TrackingHotKeyPressed() {
    const CGEventFlags flags = CGEventSourceFlagsState(kCGEventSourceStateHIDSystemState);
    const bool alt_pressed = (flags & kCGEventFlagMaskAlternate) != 0;
    const bool shift_pressed = (flags & kCGEventFlagMaskShift) != 0;

    const bool t_pressed = CGEventSourceKeyState(kCGEventSourceStateHIDSystemState, 17);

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
    const CGEventFlags flags = CGEventSourceFlagsState(kCGEventSourceStateHIDSystemState);
    const bool alt_pressed = (flags & kCGEventFlagMaskAlternate) != 0;
    const bool shift_pressed = (flags & kCGEventFlagMaskShift) != 0;

    const bool o_pressed = CGEventSourceKeyState(kCGEventSourceStateHIDSystemState, 31);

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