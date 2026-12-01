//
// Created by Harry Skerritt on 31/10/2026.
//
#pragma once
#include "../FileIO/FileIO.h"
#include "../Tools/types.h"

#ifndef SHAREDSTATE_H
#define SHAREDSTATE_H

struct SharedState {
    std::vector<SDL_Keycode> key_binds;
    std::vector<BoundingBox> trigger_boxes;

    Vector2Int last_gaze = Vector2Int(-1, -1);

    bool can_edit = true;
    bool unsaved = false;
    bool pending_quit = false;

    bool open_save_modal = false;
    bool in_modal = false;

    bool preset_loaded = false;
    int loaded_index = -1;

    bool is_tracking = false;
    bool show_overlay = false;
    bool eye_tracking_running = false;
    bool quit_requested = false;

};

#endif //SHAREDSTATE_H
