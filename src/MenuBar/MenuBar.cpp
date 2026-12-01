//
// Created by Harry Skerritt on 01/12/2026.
//

#include <iostream>
#include "MenuBar.h"
#include "ShortcutKeys.h"
#include "../MainWindow/MainWindow.h"

MenuBar::MenuBar(SharedState *shared_state, MainWindow* main_window)
    : m_shared_state(shared_state), m_main_window(main_window) { }

void MenuBar::Update() {
    ProcessPendingImport();
    ProcessPendingExport();
}

void MenuBar::HandleEvents(const SDL_Event &event) {
    if (event.type == SDL_EVENT_KEY_DOWN && !event.key.repeat) {

        // Get Mod Keys
        const SDL_Keymod mods = SDL_GetModState();

#if defined(__APPLE__)
        const bool primary_mod = (mods & SDL_KMOD_GUI) != 0;
        const bool has_shift   = (mods & SDL_KMOD_SHIFT) != 0;
        const bool has_alt     = (mods & SDL_KMOD_ALT) != 0;
        const bool has_ctrl    = (mods & SDL_KMOD_CTRL) != 0;
        const bool plain_primary = primary_mod && !has_shift && !has_alt && !has_ctrl;
#else
        const bool primary_mod = ((mods & SDL_KMOD_GUI) != 0) || ((mods & SDL_KMOD_CTRL) != 0);
        const bool has_shift   = (mods & SDL_KMOD_SHIFT) != 0;
        const bool has_alt     = (mods & SDL_KMOD_ALT) != 0;
        const bool plain_primary = primary_mod && !has_shift && !has_alt;
#endif

        // Config Export = Cmd+E
        if (plain_primary && event.key.key == SDLK_E) {
            ExportConfig();
            return;
        }

        // Import Config = Cmd+I
        if (plain_primary && event.key.key == SDLK_I) {
            ImportConfig();
            return;
        }

        // Load Presets Cmd+Alt+{index}
        if (primary_mod && has_alt && !has_shift) {
            switch (event.key.key) {
                case SDLK_1: LoadPreset(1); break;
                case SDLK_2: LoadPreset(2); break;
                case SDLK_3: LoadPreset(3); break;
                case SDLK_4: LoadPreset(4); break;
                default: break;
            }
        }

        // Save Preset Cmd+P
        if (primary_mod && has_alt && !has_shift && event.key.key == SDLK_P) {
            SavePreset();
            return;
        }

        // Quit Cmd+Q
        if (plain_primary && event.key.key == SDLK_Q) {
            m_shared_state->quit_requested = true;
            return;
        }

    }
}

void MenuBar::DrawMenuBar(ImFont* m_ui_font) {
    if (ImGui::BeginMainMenuBar()) {
        ImGui::PushFont(m_ui_font);

        if (ImGui::BeginMenu("File")) {
            if (ImGui::MenuItem("Import Config", GetNormalisedShortcut("I", ModifierKey::Super))) ImportConfig();
            if (ImGui::MenuItem("Export Config", GetNormalisedShortcut("E", ModifierKey::Super))) ExportConfig();

            ImGui::Separator();

            if (ImGui::BeginMenu("Load Preset")) {
                if (ImGui::MenuItem("Preset 1", GetNormalisedShortcut("1", ModifierKey::Super | ModifierKey::Alt))) LoadPreset(1);
                if (ImGui::MenuItem("Preset 2", GetNormalisedShortcut("2", ModifierKey::Super | ModifierKey::Alt))) LoadPreset(2);
                if (ImGui::MenuItem("Preset 3", GetNormalisedShortcut("3", ModifierKey::Super | ModifierKey::Alt))) LoadPreset(3);
                if (ImGui::MenuItem("Preset 4", GetNormalisedShortcut("4", ModifierKey::Super | ModifierKey::Alt))) LoadPreset(4);
                ImGui::EndMenu();
            }

            if (ImGui::MenuItem("Save Preset", GetNormalisedShortcut("P", ModifierKey::Super | ModifierKey::Alt))) SavePreset();

            ImGui::Separator();

            if (ImGui::MenuItem("Quit", GetNormalisedShortcut("Q", ModifierKey::Super))) {
                m_shared_state->quit_requested = true;
            }

            ImGui::EndMenu();
        }

        if (ImGui::BeginMenu("Window")) {
            if (ImGui::MenuItem("Toggle Overlay", GetNormalisedShortcut("O", ModifierKey::Alt | ModifierKey::Shift))) {
                m_shared_state->show_overlay = !m_shared_state->show_overlay;
            }

            if (ImGui::MenuItem("Toggle Tracking", GetNormalisedShortcut("T", ModifierKey::Alt | ModifierKey::Shift))) {
                m_shared_state->eye_tracking_running = !m_shared_state->eye_tracking_running;
            }

            ImGui::EndMenu();
        }

        ImGui::PopFont();
        ImGui::EndMainMenuBar();
    }
}

// Import Config
void MenuBar::ImportConfig() {
    std::cout << "Import Config" << std::endl;
    OpenFileDialogue(true);
}

void MenuBar::ProcessPendingImport() {
    std::string chosen_path;
    {
        std::lock_guard<std::mutex> lock(m_dialogue_mutex);
        if (!m_pending_import_path.has_value()) {
            return;
        }
        chosen_path = *m_pending_import_path;
        m_pending_import_path.reset();
    }

    if (!m_shared_state) return;

    FileIO::SetConfigPath(chosen_path);
    AppConfig config = FileIO::LoadConfig();

    m_shared_state->key_binds = config.key_binds;
    m_shared_state->trigger_boxes = config.trigger_boxes;

    m_main_window->m_selected_key_indexes.clear();
    m_main_window->LoadExistingKeyBinds();

    m_main_window->m_trigger_boxes.clear();
    m_main_window->LoadExistingTriggerBoxes();
}

// Export Config
void MenuBar::ExportConfig() {
    std::cout << "Export Config" << std::endl;
    OpenFileDialogue(false);
}

void MenuBar::ProcessPendingExport() {
    std::string chosen_path;
    {
        std::lock_guard<std::mutex> lock(m_dialogue_mutex);
        if (!m_pending_export_path.has_value()) {
            return;
        }
        chosen_path = *m_pending_export_path;
        m_pending_export_path.reset();
    }

    if (!m_shared_state) return;
    std::filesystem::path out_path(chosen_path);
    if (!out_path.has_extension()) {
        out_path += ".txt";
    }

    AppConfig config;
    config.key_binds = m_shared_state->key_binds;
    config.trigger_boxes = m_shared_state->trigger_boxes;

    FileIO::SetConfigPath(out_path.string());
    FileIO::SaveConfig(config);
}

// Presets
void MenuBar::LoadPreset(int preset) {
    std::cout << "Load Preset " << preset << std::endl;
    std::string preset_path = "assets/presets/";

    switch (preset) {
        case 1: preset_path += "preset_01.txt"; break;
        case 2: preset_path += "preset_02.txt"; break;
        case 3: preset_path += "preset_03.txt"; break;
        case 4: preset_path += "preset_04.txt"; break;
        default: preset_path = "error";
    }

    if (preset_path == "error") {
        std::cerr << "Preset " << preset << " not found!" << std::endl;
        return;
    }

    FileIO::SetConfigPath(preset_path);
    AppConfig config = FileIO::LoadConfig();

    m_shared_state->key_binds = config.key_binds;
    m_shared_state->trigger_boxes = config.trigger_boxes;

    m_main_window->m_selected_key_indexes.clear();
    m_main_window->LoadExistingKeyBinds();

    m_main_window->m_trigger_boxes.clear();
    m_main_window->LoadExistingTriggerBoxes();
}

void MenuBar::SavePreset() {

}

// Dialogue Helper
void MenuBar::OpenFileDialogue(bool is_input, const SDL_DialogFileFilter *filters, int num_filters) {

    static const SDL_DialogFileFilter default_filters[] = {
        { "Text Config", "txt" },
        { "All Files", "*" }
    };

    if (!filters || num_filters <= 0) {
        filters = default_filters;
        num_filters = static_cast<int>(SDL_arraysize(default_filters));
    }

    m_dialogue_is_input = is_input;
    SDL_Window* window = m_main_window ? m_main_window->GetSDLWindow() : nullptr;

    auto callback = [](void* userdata, const char* const* filelist, int filter) {
        (void)filter;
        auto* self = static_cast<MenuBar*>(userdata);
        if (!self) return;

        if (!filelist) {
            SDL_Log("SDL file dialogue failed: %s", SDL_GetError());
            return;
        }

        if (!filelist[0]) return;

        std::lock_guard<std::mutex> lock(self->m_dialogue_mutex);
        if (self->m_dialogue_is_input) self->m_pending_import_path = filelist[0];
        else self->m_pending_export_path = filelist[0];
    };

    if (is_input) {
        SDL_ShowOpenFileDialog(callback, this, window, filters, num_filters, nullptr, false);
    } else {
        SDL_ShowSaveFileDialog(callback, this, window, filters, num_filters, nullptr);
    }
}






