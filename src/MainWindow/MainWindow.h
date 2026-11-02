//
// Created by Harry Skerritt on 19/10/2026.
//

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <memory>
#include <string>
#include <iostream>

#include <SDL3/SDL.h>
#include "imgui.h"
#include "imgui_internal.h"

#include "../Tools/Colours.h"
#include "../Window/Window.h"
#include "../EyeTracker/EyeTracker.h"
#include "../ToolWindow/ToolWindow.h"

// TEMP
enum class LookingAt {
    NONE,
    TOP_LEFT,
    TOP_RIGHT,
    BOTTOM_LEFT,
    BOTTOM_RIGHT,
};

class MainWindow : public Window {
public:
    MainWindow(const char* title, Vector2Int size, SharedState* shared_state, EyeTracker* eye_tracker);
    ~MainWindow() override;

    void HandleEvent(const SDL_Event &event) override;
    void Update() override;

    bool HasOpenSubWindow() const;


protected:
    void DrawUI() override;

private:
    SharedState* m_shared_state;
    EyeTracker* m_eye_tracker = nullptr;

    // Panel Setup
    ImVec2 m_window_pos;
    ImVec2 m_window_size;
    ImGuiWindowFlags m_window_flags;

    float m_right_panel_width = 400.0f;
    float m_top_panel_height = 90.0f;
    float m_left_panel_width = 880.0f;

    void DrawKeybindPanel();
    void DrawTopPanel();
    void DrawMonitorPanel();


    // --- Keybinds Panel ---
    std::vector<KeyMapping> m_key_list;
    std::vector<const char *> m_key_name_cache;

    int m_selected_tl = 0;
    int m_selected_tr = 0;
    int m_selected_bl = 0;
    int m_selected_br = 0;

    // --- Monitor Panel ---
    Vector2Int m_screen_size = { -1, -1 };
    PosSize m_monitor_params = { 0, 0, 0, 0 };
    float m_monitor_scale_factor = 0.4f;

    void LoadExistingTriggerBoxes();
    std::vector<BoundingBox> m_trigger_boxes;
    void DrawTriggerBoxes(ImDrawList* draw_list) const;

    // --- Other ---
    std::unique_ptr<ToolWindow> m_tool_window = nullptr;

    /*
    LookingAt m_curr_looking_at = LookingAt::NONE;
    std::string m_looking_at_str;

    // Debug Window Colours
    ImVec4 m_curr_background_colour;
    ImVec4 m_default_background_colour = ImVec4(0.42, 0.42, 0.42, 1.0);

    ImVec4 m_top_left_colour = ImVec4(1.0, 0.0, 0.5, 1.0);
    ImVec4 m_top_right_colour = ImVec4(0.5, 0.9, 0.07, 1.0);
    ImVec4 m_btm_left_colour = ImVec4(0.9, 0.6, 0.07, 1.0);
    ImVec4 m_btm_right_colour = ImVec4(0.07, 0.7, 0.9, 1.0);
    */

};



#endif //MAINWINDOW_H
