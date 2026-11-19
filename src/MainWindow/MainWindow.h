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
#include "../Tools/SharedState.h"
#include "../VirtualKeyboard/KeyMap.h"

enum class ModifierKey : uint32_t {
    None  = 0,
    Ctrl  = 1u << 0,
    Shift = 1u << 1,
    Alt   = 1u << 2,
    Super = 1u << 3,
};

inline ModifierKey operator|(ModifierKey a, ModifierKey b) {
    return static_cast<ModifierKey>(static_cast<uint32_t>(a) | static_cast<uint32_t>(b));
}

inline ModifierKey operator&(ModifierKey a, ModifierKey b) {
    return static_cast<ModifierKey>(static_cast<uint32_t>(a) & static_cast<uint32_t>(b));
}

inline ModifierKey& operator|=(ModifierKey& a, ModifierKey b) {
    a = a | b;
    return a;
}

inline bool HasModifier(ModifierKey flags, ModifierKey bit) {
    return (static_cast<uint32_t>(flags) & static_cast<uint32_t>(bit)) != 0;
}

class MainWindow : public Window {
public:
    MainWindow(const char* title, Vector2Int size, SharedState* shared_state, EyeTracker* eye_tracker);
    ~MainWindow() override;

    void HandleEvent(const SDL_Event &event) override;
    void Update() override;


protected:
    void DrawUI() override;

private:
    SharedState* m_shared_state;
    EyeTracker* m_eye_tracker = nullptr;

    // Menu Bar Stuff
    void DrawMenuBar();
    const char* GetNormalisedShortcut( std::string key, ModifierKey modifier = ModifierKey::None );

    void ImportConfig();
    void ProcessPendingImport();

    void ExportConfig();
    void LoadPreset(int preset);

    // Import / Export Config
    std::mutex m_dialog_mutex;
    std::optional<std::string> m_pending_import_path;

    // Cursors
    SDL_Cursor* m_crosshair_cursor = nullptr;
    SDL_Cursor* m_not_allowed_cursor = nullptr;
    SDL_Cursor* m_default_cursor = nullptr;

    // Mouse Functionality
    bool m_left_mouse_pressed = false;
    Vector2 m_mouse_press_pos = { 0.0f, 0.0f };
    Vector2 m_mouse_current_pos = { 0.0f, 0.0f };
    Vector2 m_mouse_release_pos = { 0.0f, 0.0f };

    void ResetMouse();

    // Panel Setup
    ImVec2 m_window_pos;
    ImVec2 m_window_size;
    ImGuiWindowFlags m_window_flags{};

    float m_right_panel_width = 400.0f;
    float m_top_panel_height = 90.0f;
    float m_left_panel_width = 880.0f;

    void DrawKeybindPanel();
    void DrawTopPanel() const;
    void DrawMonitorPanel();


    // --- Keybinds Panel ---
    std::vector<KeyMapping> m_key_list;
    std::vector<const char *> m_key_name_cache;
    std::vector<int> m_selected_key_indexes;

    void LoadExistingKeyBinds();

    // --- Monitor Panel ---
    Vector2Int m_screen_size = { -1, -1 };
    PosSize m_monitor_params = { 0, 0, 0, 0 };
    float m_monitor_scale_factor = 0.4f;

    ImDrawList* m_monitor_draw_list = nullptr;
    std::vector<BoundingBox> m_trigger_boxes;
    bool m_legal_placement = false;
    bool m_should_draw_curr_box = false;

    void LoadExistingTriggerBoxes();
    void DrawCurrentBox(ImDrawList* draw_list);
    void UpdateMonitor();
    void DrawTriggerBoxes(ImDrawList* draw_list) const;


    // --- Other ---
    void CompileAndSaveConfig() const;
    bool IsInsideAnyTriggerBox(const Vector2& pos) const;
    int GetClickedBox (const Vector2& pos) const;
};



#endif //MAINWINDOW_H
