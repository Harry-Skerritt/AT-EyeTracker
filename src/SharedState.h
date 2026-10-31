//
// Created by Harry Skerritt on 31/10/2026.
//

#include <SDL3/SDL_keyboard.h>

#ifndef SHAREDSTATE_H
#define SHAREDSTATE_H

struct SharedState {
    SDL_Keycode chosen_key_tl = SDLK_1;
    SDL_Keycode chosen_key_tr = SDLK_2;
    SDL_Keycode chosen_key_bl = SDLK_3;
    SDL_Keycode chosen_key_br = SDLK_4;

    bool is_tracking = false;
    bool tool_window_open = false;
};

#endif //SHAREDSTATE_H
