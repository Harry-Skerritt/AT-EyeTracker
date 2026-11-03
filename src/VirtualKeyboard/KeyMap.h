//
// Created by Harry Skerritt on 31/10/2026.
//

#ifndef KEYMAP_H
#define KEYMAP_H
#include "SDL3/SDL_keycode.h"
#include <vector>
#include <string>

struct KeyMapping {
    SDL_Keycode keycode;
    const char* name;
};

class KeyMap {
public:
    static const std::vector<KeyMapping>& GetCommonKeys() {
        static const std::vector<KeyMapping> keys = {
            { SDLK_A, "A" }, { SDLK_B, "B" }, { SDLK_C, "C" }, { SDLK_D, "D" },
            { SDLK_E, "E" }, { SDLK_F, "F" }, { SDLK_G, "G" }, { SDLK_H, "H" },
            { SDLK_I, "I" }, { SDLK_J, "J" }, { SDLK_K, "K" }, { SDLK_L, "L" },
            { SDLK_M, "M" }, { SDLK_N, "N" }, { SDLK_O, "O" }, { SDLK_P, "P" },
            { SDLK_Q, "Q" }, { SDLK_R, "R" }, { SDLK_S, "S" }, { SDLK_T, "T" },
            { SDLK_U, "U" }, { SDLK_V, "V" }, { SDLK_W, "W" }, { SDLK_X, "X" },
            { SDLK_Y, "Y" }, { SDLK_Z, "Z" },

            { SDLK_0, "0" }, { SDLK_1, "1" }, { SDLK_2, "2" }, { SDLK_3, "3" },
            { SDLK_4, "4" }, { SDLK_5, "5" }, { SDLK_6, "6" }, { SDLK_7, "7" },
            { SDLK_8, "8" }, { SDLK_9, "9" },

            { SDLK_SPACE, "Space" },
            { SDLK_RETURN, "Return" },
            { SDLK_ESCAPE, "Escape" },
            { SDLK_BACKSPACE, "Backspace" },
            { SDLK_TAB, "Tab" },

            { SDLK_F1, "F1" }, { SDLK_F2, "F2" }, { SDLK_F3, "F3" }, { SDLK_F4, "F4" },
            { SDLK_F5, "F5" }, { SDLK_F6, "F6" }, { SDLK_F7, "F7" }, { SDLK_F8, "F8" },
            { SDLK_F9, "F9" }, { SDLK_F10, "F10" }, { SDLK_F11, "F11" }, { SDLK_F12, "F12" },

            { SDLK_UP, "Up Arrow" }, { SDLK_DOWN, "Down Arrow" },
            { SDLK_LEFT, "Left Arrow" }, { SDLK_RIGHT, "Right Arrow" }
        };
        return keys;
    }

    static int GetIndexForKeycode(SDL_Keycode keycode) {
        const auto& keys = GetCommonKeys();
        for (size_t i = 0; i < keys.size(); ++i) {
            if (keys[i].keycode == keycode) {
                return static_cast<int>(i);
            }
        }
        return 0;
    }
};

#endif //KEYMAP_H
