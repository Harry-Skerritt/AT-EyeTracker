//
// Created by Harry Skerritt on 01/12/2026.
//

#include <iostream>
#include "MenuBar.h"
#include "ShortcutKeys.h"
#include "../MainWindow/MainWindow.h"

MenuBar::MenuBar(SharedState *shared_state, MainWindow* main_window)
    : m_shared_state(shared_state), m_main_window(main_window)
{
    InitialisePresets();
}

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

        // New Config = Cmd+N
        if (plain_primary && event.key.key == SDLK_N) {
            NewConfig();
            return;
        }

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
                case SDLK_1: LoadPreset(0); break;
                case SDLK_2: LoadPreset(1); break;
                case SDLK_3: LoadPreset(2); break;
                case SDLK_4: LoadPreset(3); break;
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
            if (ImGui::MenuItem("New Config", GetNormalisedShortcut("N", ModifierKey::Super))) NewConfig();

            ImGui::Separator();

            if (ImGui::MenuItem("Import Config", GetNormalisedShortcut("I", ModifierKey::Super))) ImportConfig();
            if (ImGui::MenuItem("Export Config", GetNormalisedShortcut("E", ModifierKey::Super))) ExportConfig();

            ImGui::Separator();

            if (ImGui::BeginMenu("Load Preset")) {

                for (size_t i = 0; i < m_preset_files.size(); ++i) {
                    const std::string index_str = std::to_string(i + 1);
                    const std::string title_str = "Preset " + index_str;

                    const char* shortcut = nullptr;
                    std::string shortcut_str;
                    if (i < 9) {
                        shortcut_str = GetNormalisedShortcut(index_str.c_str(), ModifierKey::Super | ModifierKey::Alt);
                        shortcut = shortcut_str.c_str();
                    }

                    if (ImGui::MenuItem(title_str.c_str(), shortcut)) {
                        LoadPreset(static_cast<int>(i));
                    }
                }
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

void MenuBar::ContinuePendingAction() {
    PendingAction action = m_pending_action;
    m_pending_action = {};

    switch (action.type) {
        case PendingActionType::NewConfig:
            ApplyNewConfig();
            break;
        case PendingActionType::ImportConfig:
            OpenFileDialogue(true);
            break;
        case PendingActionType::LoadPreset:
            ApplyLoadPreset(action.preset_id);
            break;
        default: break;
    }
}


// New
void MenuBar::NewConfig() {
#ifdef DEBUG_MODE
    std::cout << "Creating New Config..." << std::endl;
#endif

    if (!m_shared_state) return;

    if (m_shared_state->unsaved) {
        m_pending_action = { PendingActionType::NewConfig, 0 };
        m_shared_state->open_save_modal = true;
        return;
    }

    ApplyNewConfig();
}

void MenuBar::ApplyNewConfig() const {
    m_shared_state->key_binds.clear();
    m_shared_state->trigger_boxes.clear();

    m_main_window->m_monitor_triggers->LoadKeyBinds();
    m_main_window->m_monitor_triggers->LoadTriggerBoxes();

    FileIO::SetConfigPath("");

    m_shared_state->can_edit = true;
    m_shared_state->unsaved = false;
    m_shared_state->preset_loaded = false;
    m_shared_state->loaded_index = -1;
}



// Import Config
void MenuBar::ImportConfig() {
#ifdef DEBUG_MODE
    std::cout << "Importing Config..." << std::endl;
#endif

    if (!m_shared_state) return;

    if (m_shared_state->unsaved) {
        m_pending_action = { PendingActionType::ImportConfig, 0 };
        m_shared_state->open_save_modal = true;
        return;
    }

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
    m_shared_state->can_edit = config.can_edit;
    m_shared_state->preset_loaded = false;
    m_shared_state->loaded_index = -1;

    m_main_window->m_monitor_triggers->LoadKeyBinds();
    m_main_window->m_monitor_triggers->LoadTriggerBoxes();
}

// Export Config
void MenuBar::SaveConfig() {
    m_from_save_modal = true;
    ExportConfig();
}

void MenuBar::ExportConfig() {
#ifdef DEBUG_MODE
    std::cout << "Exporting Config..." << std::endl;
#endif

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

    if (!m_shared_state) {
        m_from_save_modal = false;
        m_pending_action = {};
        return;
    }

    std::filesystem::path out_path(chosen_path);
    if (!out_path.has_extension()) {
        out_path += ".okc";
    }

    AppConfig config;
    config.key_binds = m_shared_state->key_binds;
    config.trigger_boxes = m_shared_state->trigger_boxes;
    config.can_edit = m_shared_state->can_edit;

    FileIO::SetConfigPath(out_path.string());
    const bool saved = FileIO::SaveConfig(config);

    if (m_from_save_modal) {
        m_from_save_modal = false;
        if (saved) {
            m_shared_state->unsaved = false;
            m_shared_state->in_modal = false;

            if (m_shared_state->pending_quit) {
                m_shared_state->quit_requested = true;
                m_pending_action = {};
            } else {
                ContinuePendingAction();
            }
        } else {
            m_pending_action = {};
            m_shared_state->in_modal = false;
            m_shared_state->pending_quit = false;
        }
    }
}

// Presets
void MenuBar::InitialisePresets() {
    m_preset_files.clear();

    std::error_code ec;
    if (!std::filesystem::exists(m_preset_path, ec) || !std::filesystem::is_directory(m_preset_path, ec)) {
        return;
    }

    for (const auto& entry : std::filesystem::directory_iterator(m_preset_path, ec)) {
        if (entry.is_regular_file() && entry.path().extension() == ".okc") {
            std::string filename = entry.path().filename().string();
            m_preset_files.push_back(filename);
#ifdef DEBUG_MODE
            std::cout << "Found Preset File: " << filename << std::endl;
#endif
        }
    }

    std::sort(m_preset_files.begin(), m_preset_files.end());
}


void MenuBar::LoadPreset(int preset) {
#ifdef DEBUG_MODE
    std::cout << "Load Preset " << preset << std::endl;
#endif

    if (!m_shared_state) return;

    if (m_shared_state->unsaved) {
        m_pending_action = { PendingActionType::LoadPreset, preset };
        m_shared_state->open_save_modal = true;
        return;
    }

    ApplyLoadPreset(preset);
}

void MenuBar::ApplyLoadPreset(int preset) const {
    std::string preset_path = "error";

    if (preset >= 0 && static_cast<size_t>(preset) < m_preset_files.size()) {
        preset_path = m_preset_path + m_preset_files[preset];
    }

    if (preset_path == "error") {
        std::cerr << "Preset " << preset << " not found!" << std::endl;
        return;
    }

    FileIO::SetConfigPath(preset_path);
    AppConfig config = FileIO::LoadConfig();

    m_shared_state->key_binds = config.key_binds;
    m_shared_state->trigger_boxes = config.trigger_boxes;
    m_shared_state->can_edit = config.can_edit;
    m_shared_state->preset_loaded = true;
    m_shared_state->loaded_index = preset;

    m_main_window->m_monitor_triggers->LoadKeyBinds();
    m_main_window->m_monitor_triggers->LoadTriggerBoxes();
}


void MenuBar::SavePreset() {
#ifdef DEBUG_MODE
    std::cout << "Saving Preset..." << std::endl;
#endif

    int next_preset = m_preset_files.size() + 1;
    std::string preset_file_name = "preset_" + std::format("{:02d}", next_preset) + ".okc";
    std::string chosen_path = m_preset_path + preset_file_name;
    m_preset_files.push_back(preset_file_name);

#ifdef DEBUG_MODE
    std::cout << "New Preset Name: " << chosen_path << std::endl;
#endif

    if (!m_shared_state) {
        m_from_save_modal = false;
        m_pending_action = {};
        return;
    }

    m_shared_state->unsaved = false;
    m_shared_state->preset_loaded = true;
    m_shared_state->loaded_index = next_preset;

    AppConfig config;
    config.key_binds = m_shared_state->key_binds;
    config.trigger_boxes = m_shared_state->trigger_boxes;
    config.can_edit = true;
    config.is_preset = true;

    FileIO::SetConfigPath(chosen_path);
    FileIO::SaveConfig(config);
}

// Dialogue Helper
void MenuBar::OpenFileDialogue(bool is_input, const SDL_DialogFileFilter *filters, int num_filters) {

    static const SDL_DialogFileFilter default_filters[] = {
        { "OcuKey Config", "okc" },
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

        if (!filelist || !filelist[0]) {
            if (!filelist) {
                SDL_Log("SDL file dialogue failed: %s", SDL_GetError());
            }

            self->m_from_save_modal = false;
            self->m_pending_action = {};
            if (self->m_shared_state) {
                self->m_shared_state->in_modal = false;
                self->m_shared_state->pending_quit = false;
            }
            return;
        }



        std::lock_guard<std::mutex> lock(self->m_dialogue_mutex);
        if (self->m_dialogue_is_input) self->m_pending_import_path = filelist[0];
        else self->m_pending_export_path = filelist[0];
    };

    if (is_input) {
        SDL_ShowOpenFileDialog(callback, this, window, filters, num_filters, nullptr, false);
    } else {
        const char* default_name = "config.okc";
        SDL_ShowSaveFileDialog(callback, this, window, filters, num_filters, default_name);
    }
}






