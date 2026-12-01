//
// Created by Harry Skerritt on 01/12/2026.
//

#ifndef MENUBAR_H
#define MENUBAR_H
#include <mutex>
#include "../Tools/SharedState.h"
#include <SDL3/SDL.h>
#include "imgui.h"
#include "imgui_internal.h"

class MainWindow;

enum class PendingActionType {
    None,
    NewConfig,
    ImportConfig,
    LoadPreset
};

struct PendingAction {
    PendingActionType type = PendingActionType::None;
    int preset_id = 0;
};

class MenuBar {
public:
    MenuBar(SharedState* shared_state, MainWindow* main_window);
    ~MenuBar() = default;

    void Update();
    void HandleEvents(const SDL_Event &event);
    void DrawMenuBar(ImFont* m_ui_font);

    void SaveConfig();
    void ContinuePendingAction();

private:
    SharedState* m_shared_state = nullptr;
    MainWindow* m_main_window = nullptr;

    // New
    void NewConfig();
    void ApplyNewConfig() const;

    // Import Settings
    void ImportConfig();
    void ProcessPendingImport();

    // Export Settings
    void ExportConfig();
    void ProcessPendingExport();

    // Presets
    void InitialisePresets();
    void SavePreset();
    void LoadPreset(int index);
    void ApplyLoadPreset(int index) const;

    void OpenFileDialogue(
        bool is_input,
        const SDL_DialogFileFilter* filters = nullptr,
        int num_filters = 0);

    std::mutex m_dialogue_mutex;
    std::optional<std::string> m_pending_import_path;
    std::optional<std::string> m_pending_export_path;

    std::string m_preset_path = "assets/presets/";
    std::vector<std::string> m_preset_files;

    bool m_dialogue_is_input = false;
    bool m_from_save_modal = false;
    PendingAction m_pending_action;
};


#endif //MENUBAR_H
