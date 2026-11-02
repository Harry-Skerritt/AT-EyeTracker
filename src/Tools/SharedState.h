//
// Created by Harry Skerritt on 31/10/2026.
//

#include <SDL3/SDL_keyboard.h>
#include "../Tools/types.h"

#ifndef SHAREDSTATE_H
#define SHAREDSTATE_H

struct SharedState {
    SDL_Keycode chosen_key_tl = SDLK_1;
    SDL_Keycode chosen_key_tr = SDLK_2;
    SDL_Keycode chosen_key_bl = SDLK_3;
    SDL_Keycode chosen_key_br = SDLK_4;

    bool is_tracking = false;
    bool tool_window_open = false;

    float padding = 100.0f;
    // Stored in 'Full Screen Size'
    BoundingBox trigger_boxes[4] = {
        { { 0.0f, 0.0f }, { (1920.0f / 2.0f) - padding, (1080.0f / 2.0f) - padding } },
        { { (1920.0f / 2.0f) + padding, 0.0f }, { 1920.0f, (1080.0f / 2.0f) - padding } },
        { { 0.0f, ( 1080.0f / 2.0f) + padding }, { (1920.0f / 2.0f) - padding, 1080.0f } },
        { { (1920.0f / 2.0f) + padding, (1080.0f / 2.0f) + padding }, { 1920.0f, 1080.0f } }
    };
};

#endif //SHAREDSTATE_H
