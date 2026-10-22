//
// Created by Harry Skerritt on 22/10/2026.
//

#include <iostream>

#include "VirtualKeyboard.h"
#include <CoreGraphics/CoreGraphics.h>

void VirtualKeyboard::TypeCharacter(char character) {
    // Create the event source
    CGEventSourceRef source_ref = CGEventSourceCreate(kCGEventSourceStateHIDSystemState);

    // Get character & length
    const UniChar uni_char = static_cast<unsigned char>(character);
    const auto uni_char_count = static_cast<UniCharCount>(uni_char);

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



