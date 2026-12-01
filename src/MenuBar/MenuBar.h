//
// Created by Harry Skerritt on 01/12/2026.
//

#ifndef MENUBAR_H
#define MENUBAR_H
#include <mutex>
#include "../tools/SharedState.h"
#include <SDL3/SDL.h>
#include "imgui.h"
#include "imgui_internal.h"

class MainWindow;

class MenuBar {
public:
    MenuBar(SharedState* shared_state, MainWindow* main_window);
    ~MenuBar() = default;

    void Update();
    void HandleEvents(const SDL_Event &event);
    void DrawMenuBar(ImFont* m_ui_font);

private:
    SharedState* m_shared_state = nullptr;
    MainWindow* m_main_window = nullptr;

    // Import Settings
    void ImportConfig();
    void ProcessPendingImport();

    // Export Settings
    void ExportConfig();
    void ProcessPendingExport();

    // Presets
    void SavePreset();
    void LoadPreset(int index);

    void OpenFileDialogue(
        bool is_input,
        const SDL_DialogFileFilter* filters = nullptr,
        int num_filters = 0);

    std::mutex m_dialogue_mutex;
    std::optional<std::string> m_pending_import_path;
    std::optional<std::string> m_pending_export_path;
    bool m_dialogue_is_input = false;
};


#endif //MENUBAR_H
