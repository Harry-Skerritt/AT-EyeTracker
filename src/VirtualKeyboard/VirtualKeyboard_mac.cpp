//
// Created by Harry Skerritt on 22/10/2026.
//

#if defined(__APPLE__)
#include <iostream>
#include "VirtualKeyboard.h"
#include <CoreGraphics/CoreGraphics.h>


void VirtualKeyboard::TypeKeycode(SDL_Keycode keycode) {
    const char* key_name = SDL_GetKeyName(keycode);

    if (key_name != nullptr && key_name[0] != '\0' && key_name[1] == '\0') {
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