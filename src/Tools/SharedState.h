//
// Created by Harry Skerritt on 31/10/2026.
//
#include "../FileIO/FileIO.h"
#include "../Tools/types.h"

#ifndef SHAREDSTATE_H
#define SHAREDSTATE_H

struct SharedState {
    std::vector<SDL_Keycode> key_binds;
    std::vector<BoundingBox> trigger_boxes;

    bool is_tracking = false;
    bool show_overlay = false;
};

#endif //SHAREDSTATE_H
