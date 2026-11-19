//
// Created by Harry Skerritt on 19/10/2026.
//

#include "MainWindow.h"

#include "../Tools/Graphics.h"
#include "../Tools/Math.h"

MainWindow::MainWindow(const char *title, const Vector2Int size, SharedState* shared_state, EyeTracker* eye_tracker)
    : Window(title, size, true), m_shared_state(shared_state), m_eye_tracker(eye_tracker)
{
    // Keybind Setup
    m_key_list = KeyMap::GetCommonKeys();

    if (m_key_name_cache.empty()) {
        m_key_name_cache.reserve(m_key_list.size());
        for (const auto &key: m_key_list) {
            m_key_name_cache.push_back(key.name);
        }
    }

    // Draw Var Setup
    m_screen_size = ScreenHelpers::GetScreenSize();
    if (m_screen_size.x == -1 || m_screen_size.y == -1) {
        std::cerr << "Failed to get screen size... skipping monitor draw calls" << std::endl;
        return;
    }

    m_left_panel_width = static_cast<float>(size.x) - m_right_panel_width;

    m_monitor_params.x = ((m_left_panel_width - (static_cast<float>(m_screen_size.x) * m_monitor_scale_factor)) / 2);
    m_monitor_params.y = m_top_panel_height + 100.0f;
    m_monitor_params.w = (static_cast<float>(m_screen_size.x) * m_monitor_scale_factor);
    m_monitor_params.h = (static_cast<float>(m_screen_size.y) * m_monitor_scale_factor);

    // Cursor Setup
    m_not_allowed_cursor = SDL_CreateSystemCursor(SDL_SYSTEM_CURSOR_NOT_ALLOWED);
    m_crosshair_cursor = SDL_CreateSystemCursor(SDL_SYSTEM_CURSOR_CROSSHAIR);
    m_default_cursor = SDL_CreateSystemCursor(SDL_SYSTEM_CURSOR_DEFAULT);

    LoadExistingKeyBinds();
    LoadExistingTriggerBoxes();
}

MainWindow::~MainWindow() {
    SDL_DestroyCursor(m_not_allowed_cursor);
    SDL_DestroyCursor(m_crosshair_cursor);
    SDL_DestroyCursor(m_default_cursor);
    CloseWindow();
}

void MainWindow::HandleEvent(const SDL_Event &event) {
    Window::HandleEvent(event);

    if (m_target_id != 0 && m_target_id == GetWindowID()) {
        if (event.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED || event.type == SDL_EVENT_QUIT) {
            m_shared_state->quit_requested = true;
        }
    }

    // Menu Keybinds
    if (event.type == SDL_EVENT_KEY_DOWN && !event.key.repeat) {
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

        if (plain_primary && event.key.key == SDLK_E) {
            ExportConfig();
            return;
        }

        if (plain_primary && event.key.key == SDLK_I) {
            ImportConfig();
            return;
        }

        if (primary_mod && has_alt && !has_shift) {
            switch (event.key.key) {
                case SDLK_1: LoadPreset(1); break;
                case SDLK_2: LoadPreset(2); break;
                case SDLK_3: LoadPreset(3); break;
                case SDLK_4: LoadPreset(4); break;
                default: break;
            }
        }

        if (plain_primary && event.key.key == SDLK_Q) {
            m_shared_state->quit_requested = true;
            return;
        }
    }

    // Mouse Events
    if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN && event.button.button == SDL_BUTTON_LEFT) {
        m_left_mouse_pressed = true;
        m_mouse_press_pos = { static_cast<float>(event.motion.x), static_cast<float>(event.motion.y) };
    }

    if (event.type == SDL_EVENT_MOUSE_BUTTON_UP && event.button.button == SDL_BUTTON_LEFT) {
        m_mouse_release_pos = { static_cast<float>(event.motion.x), static_cast<float>(event.motion.y) };
        m_left_mouse_pressed = false;

        if (Math::IsInside(m_mouse_press_pos, m_monitor_params) && m_legal_placement) {
            Vector2 end = Math::ClampInside(m_mouse_release_pos, m_monitor_params);

            Vector2 top_left = { std::min(m_mouse_press_pos.x, end.x), std::min(m_mouse_press_pos.y, end.y) };
            Vector2 bottom_right = { std::max(m_mouse_press_pos.x, end.x), std::max(m_mouse_press_pos.y, end.y) };

            m_trigger_boxes.push_back({ top_left, bottom_right });
            std::cout << "Added new trigger box" << std::endl;
        }

        ResetMouse();
    }

    if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN && event.button.button == SDL_BUTTON_RIGHT) {
        m_mouse_press_pos = { static_cast<float>(event.motion.x), static_cast<float>(event.motion.y) };
        if (IsInsideAnyTriggerBox(m_mouse_press_pos)) {
            int index = GetClickedBox(m_mouse_press_pos);
            if (index != -1) {
                m_trigger_boxes.erase(m_trigger_boxes.begin() + GetClickedBox(m_mouse_press_pos));
            }
        }
    }
}

void MainWindow::Update() {
    Window::Update();

    ProcessPendingImport();
    SDL_GetMouseState(&m_mouse_current_pos.x, &m_mouse_current_pos.y);
    UpdateMonitor();
}


void MainWindow::DrawUI() {
    DrawMenuBar();

    ImGui::PushFont(m_maple_sans);
    ImGuiViewport* viewport = ImGui::GetMainViewport();
    m_window_pos  = viewport->WorkPos;
    m_window_size = viewport->WorkSize;

    m_window_flags =
        ImGuiWindowFlags_NoTitleBar |
        ImGuiWindowFlags_NoResize |
        ImGuiWindowFlags_NoMove |
        ImGuiWindowFlags_NoCollapse |
        ImGuiWindowFlags_NoBringToFrontOnFocus;

    ImGui::PushStyleColor(ImGuiCol_WindowBg, Colours::background_colour);

    DrawKeybindPanel();
    DrawTopPanel();
    DrawMonitorPanel();

    ImGui::PopFont();
    ImGui::PopStyleColor();
}

// --- Menu Bar ---
void MainWindow::DrawMenuBar() {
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

const char* MainWindow::GetNormalisedShortcut(std::string key, ModifierKey modifier) {
    static thread_local std::string out;
    out.clear();

    auto append_part = [&](const char* part) {
        if (!out.empty()) {
            out += "+";
        }
        out += part;
    };

#if defined(__APPLE__)
    if (HasModifier(modifier, ModifierKey::Super))  append_part("Cmd");
    if (HasModifier(modifier, ModifierKey::Alt))    append_part("Option");
    if (HasModifier(modifier, ModifierKey::Shift))  append_part("Shift");
    if (HasModifier(modifier, ModifierKey::Ctrl))   append_part("Ctrl");
#elif defined(_WIN32)
    if (HasModifier(modifier, ModifierKey::Ctrl))  append_part("Ctrl");
    if (HasModifier(modifier, ModifierKey::Alt))   append_part("Alt");
    if (HasModifier(modifier, ModifierKey::Shift)) append_part("Shift");
    if (HasModifier(modifier, ModifierKey::Super)) append_part("Windows");
#else
    if (HasModifier(modifier, ModifierKey::Ctrl))  append_part("Ctrl");
    if (HasModifier(modifier, ModifierKey::Alt))   append_part("Alt");
    if (HasModifier(modifier, ModifierKey::Shift)) append_part("Shift");
    if (HasModifier(modifier, ModifierKey::Super)) append_part("Super");
#endif

    if (!key.empty()) {
        if (key.size() == 1 && key[0] >= 'a' && key[0] <= 'z') {
            key[0] = static_cast<char>(key[0] - ('a' - 'A'));
        }
        append_part(key.c_str());
    }

    return out.c_str();
}

void MainWindow::ImportConfig() {
    std::cout << "Import Config" << std::endl;

    static const SDL_DialogFileFilter filters[] = {
        { "Text Config", "txt" },
        { "All Files", "*" }
    };

    SDL_ShowOpenFileDialog(
        [](void* userdata, const char* const* filelist, int filter) {
            auto* self = static_cast<MainWindow*>(userdata);
            if (!self || !filelist || !filelist[0]) {
                return;
            }

            std::lock_guard<std::mutex> lock(self->m_dialog_mutex);
            self->m_pending_import_path = filelist[0];
        },
        this,
        m_window,
        filters,
        SDL_arraysize(filters),
        nullptr,
        false
    );
}

void MainWindow::ProcessPendingImport() {
    std::string chosen_path;
    {
        std::lock_guard<std::mutex> lock(m_dialog_mutex);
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

    m_selected_key_indexes.clear();
    LoadExistingKeyBinds();

    m_trigger_boxes.clear();
    LoadExistingTriggerBoxes();
}


void MainWindow::ExportConfig() {
    std::cout << "Export Config" << std::endl;
}

void MainWindow::LoadPreset(int preset) {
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

    m_selected_key_indexes.clear();
    LoadExistingKeyBinds();

    m_trigger_boxes.clear();
    LoadExistingTriggerBoxes();
}



// --- Panels ---
void MainWindow::DrawKeybindPanel() {
    ImGui::SetNextWindowPos(ImVec2(m_window_pos.x + m_window_size.x - m_right_panel_width, m_window_pos.y));
    ImGui::SetNextWindowSize(ImVec2(m_right_panel_width, m_window_size.y));
    ImGui::Begin("Keybind Panel", nullptr, m_window_flags);

    ImGui::Text("Keybinds");

    for (int i = 0; i < m_selected_key_indexes.size(); i++) {
        if (ImGui::Combo(
            std::to_string(i+1).c_str(), &m_selected_key_indexes.at(i),
            m_key_name_cache.data(), static_cast<int>(m_key_name_cache.size()))
        ) {
            m_shared_state->key_binds.at(i) = m_key_list[m_selected_key_indexes.at(i)].keycode;
            CompileAndSaveConfig();
        }
    }

    ImGui::End();
}

void MainWindow::DrawTopPanel() const {
    ImGui::SetNextWindowPos(m_window_pos);
    ImGui::SetNextWindowSize(ImVec2(m_left_panel_width, m_top_panel_height));
    ImGui::Begin("Top Bar", nullptr, m_window_flags);
    ImGui::Text("Overlay:");

    ImGui::SameLine();
    const std::string overlay_status = m_shared_state->show_overlay ? "Shown" : "Hidden";
    ImGui::Text("%s", overlay_status.c_str());

    ImGui::End();
}

// --- Monitor Panel ---
void MainWindow::DrawMonitorPanel() {
    ImGui::SetNextWindowPos(ImVec2(m_window_pos.x, m_window_pos.y + m_top_panel_height));
    ImGui::SetNextWindowSize(ImVec2(m_left_panel_width, m_window_size.y - m_top_panel_height));
    ImGui::Begin("Window Panel", nullptr, m_window_flags);


    ImGui::Text("Main Monitor - %ix%i", m_screen_size.x, m_screen_size.y);

    // Draw Monitor Outline
    m_monitor_draw_list = ImGui::GetWindowDrawList();
    Graphics::DrawFilledRectangleOutside(m_monitor_draw_list,
        m_monitor_params.x, m_monitor_params.y,
        m_monitor_params.w, m_monitor_params.h,
        Colours::monitor_colour, Colours::border_colour,
        2.0f, 10.0f);

    // Draw Trigger Boxes
    DrawTriggerBoxes(m_monitor_draw_list);
    if (m_should_draw_curr_box) DrawCurrentBox(m_monitor_draw_list);

    ImGui::End();
}

void MainWindow::DrawTriggerBoxes(ImDrawList* draw_list) const {
    for (int i = 0; i < m_trigger_boxes.size(); i++) {
        auto current = m_trigger_boxes[i];

        float width = current.end_pos.x - current.start_pos.x;
        float height = current.end_pos.y - current.start_pos.y;

        Graphics::DrawFilledRectangle(draw_list,
            current.start_pos, current.end_pos,
            Colours::trigger_box_colour, Colours::trigger_box_border_colour, 0.0f, 5.0f);

        std::string label = std::to_string(i+1);
        ImVec2 text_size = ImGui::CalcTextSize(label.c_str());

        float text_x = current.start_pos.x + (width - text_size.x) * 0.5f;
        float text_y = current.start_pos.y + (height - text_size.y) * 0.5f;
        draw_list->AddText(ImVec2(text_x, text_y), Colours::trigger_box_border_colour, label.c_str());
    }
}

void MainWindow::DrawCurrentBox(ImDrawList *draw_list) {
    m_legal_placement = true;
    ImU32 curr_colour = IM_COL32(255, 0, 255, 255);
    Vector2 current_end_pos = Math::ClampInside(m_mouse_current_pos, m_monitor_params);

    if (IsInsideAnyTriggerBox(m_mouse_current_pos)) {
        curr_colour = IM_COL32(255, 0, 0, 255);
        m_legal_placement = false;
        SDL_SetCursor(m_not_allowed_cursor);
    }

    Vector2 top_left = { std::min(m_mouse_press_pos.x, current_end_pos.x), std::min(m_mouse_press_pos.y, current_end_pos.y) };
    Vector2 bottom_right = { std::max(m_mouse_press_pos.x, current_end_pos.x), std::max(m_mouse_press_pos.y, current_end_pos.y) };

    Graphics::DrawFilledRectangle(draw_list,
        top_left, bottom_right,
        curr_colour, IM_COL32(0, 0, 0, 255));
}


void MainWindow::UpdateMonitor() {
    m_should_draw_curr_box = false;
    if (!Math::IsInside(m_mouse_current_pos, m_monitor_params)) {
        SDL_SetCursor(m_default_cursor);
        return;
    }

    if (IsInsideAnyTriggerBox(m_mouse_current_pos)) {
        SDL_SetCursor(m_not_allowed_cursor);
        return;
    }

    SDL_SetCursor(m_crosshair_cursor);

    if (m_left_mouse_pressed && Math::IsInside(m_mouse_press_pos, m_monitor_params)) {
        if (IsInsideAnyTriggerBox(m_mouse_press_pos)) {
            SDL_SetCursor(m_not_allowed_cursor);
            m_legal_placement = false;
            return;
        }
        m_should_draw_curr_box = true;
    }
}


// --- State Loading / Saving ---
void MainWindow::LoadExistingTriggerBoxes() {
    int i = 0;
    for (const auto& current : m_shared_state->trigger_boxes) {
        float x1 = (current.start_pos.x * m_monitor_scale_factor) + m_monitor_params.x;
        float y1 = (current.start_pos.y * m_monitor_scale_factor) + m_monitor_params.y;

        float x2 = (current.end_pos.x * m_monitor_scale_factor) + m_monitor_params.x;
        float y2 = (current.end_pos.y * m_monitor_scale_factor) + m_monitor_params.y;
        m_trigger_boxes.push_back({{ x1, y1}, { x2, y2}});
    }
}

void MainWindow::LoadExistingKeyBinds() {
    size_t key_bind_count = m_shared_state->key_binds.size();
    m_selected_key_indexes.reserve(key_bind_count);

    for (const auto& key_bind : m_shared_state->key_binds) {
        m_selected_key_indexes.push_back(KeyMap::GetIndexForKeycode(key_bind));
    }
}

void MainWindow::CompileAndSaveConfig() const {
    // Todo: Once added, call this when drawing new boxes
    AppConfig config;
    config.trigger_boxes = m_shared_state->trigger_boxes;
    config.key_binds = m_shared_state->key_binds;
    FileIO::SaveConfig(config);
}

// --- Mouse ---
void MainWindow::ResetMouse() {
    m_mouse_press_pos = {-1.0f, -1.0f};
    m_mouse_current_pos = {-1.0f, -1.0f};
    m_mouse_release_pos = {-1.0f, -1.0f};
}

// --- Helpers ---
bool MainWindow::IsInsideAnyTriggerBox(const Vector2 &pos) const {
    for (const auto& box : m_trigger_boxes) {
        float w = box.end_pos.x - box.start_pos.x;
        float h = box.end_pos.y - box.start_pos.y;
        if (Math::IsInside(pos, { box.start_pos.x, box.start_pos.y, w, h })) {
            return true;
        }
    }
    return false;
}

int MainWindow::GetClickedBox(const Vector2 &pos) const {
    for (int i = 0; i < m_trigger_boxes.size(); i++) {
        auto box = m_trigger_boxes[i];
        float w = box.end_pos.x - box.start_pos.x;
        float h = box.end_pos.y - box.start_pos.y;
        if (Math::IsInside(pos, { box.start_pos.x, box.start_pos.y, w, h })) {
            return i;
        }
    }
    return -1;
}
