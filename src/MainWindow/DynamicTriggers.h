//
// Created by Harry Skerritt on 01/12/2026.
//

#ifndef DYNAMICTRIGGERS_H
#define DYNAMICTRIGGERS_H
#include <SDL3/SDL.h>
#include <vector>

#include "imgui.h"
#include "../Tools/Math.h"
#include "../Tools/SharedState.h"


class DynamicTriggers {
public:
    DynamicTriggers(SharedState* shared_state, PosSize monitor_params, float monitor_scale);
    ~DynamicTriggers();

    // Trigger Boxes
    void LoadTriggerBoxes();
    std::vector<BoundingBox> GetTriggerBoxes() const;

    // Update
    void Update();
    void HandleEvents(const SDL_Event &event);

    // Render
    void DrawTriggerBoxes(ImDrawList *draw_list) const;
    void DrawCurrentBox(ImDrawList *draw_list);

    // Getters
    bool IsLegalPlacement() const { return m_legal_placement; }
    bool ShouldDrawCurrentBox() const { return m_should_draw_curr_box; }

private:
    SharedState* m_shared_state;
    PosSize m_monitor_params;
    std::vector<BoundingBox> m_trigger_boxes;

    bool m_legal_placement = false;
    bool m_should_draw_curr_box = false;
    float m_monitor_scale_factor;

    // Cursors
    SDL_Cursor* m_crosshair_cursor = nullptr;
    SDL_Cursor* m_not_allowed_cursor = nullptr;
    SDL_Cursor* m_default_cursor = nullptr;

    // Mouse Vars
    bool m_left_mouse_pressed = false;
    Vector2 m_mouse_press_pos = { 0.0f, 0.0f };
    Vector2 m_mouse_current_pos = { 0.0f, 0.0f };
    Vector2 m_mouse_release_pos = { 0.0f, 0.0f };

    // Helpers
    void ResetMouse();
};



#endif //DYNAMICTRIGGERS_H
