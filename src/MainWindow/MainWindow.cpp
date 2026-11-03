//
// Created by Harry Skerritt on 19/10/2026.
//

#include "MainWindow.h"

#include "../Tools/Graphics.h"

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


    LoadExistingKeyBinds();
    LoadExistingTriggerBoxes();
}

MainWindow::~MainWindow() {
    CloseWindow();
}

void MainWindow::HandleEvent(const SDL_Event &event) {
    Window::HandleEvent(event);

    if (event.type == SDL_EVENT_KEY_DOWN) {
        if (event.key.key == SDLK_O) {
            m_shared_state->show_overlay = !m_shared_state->show_overlay;
        }
    }
}

void MainWindow::Update() {
    Window::Update();
}


void MainWindow::DrawUI() {

    ImGuiViewport* viewport = ImGui::GetMainViewport();
    m_window_pos = viewport->Pos;
    m_window_size = viewport->Size;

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

    ImGui::PopStyleColor();
}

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
void MainWindow::DrawMonitorPanel() const {
    ImGui::SetNextWindowPos(ImVec2(m_window_pos.x, m_window_pos.y + m_top_panel_height));
    ImGui::SetNextWindowSize(ImVec2(m_left_panel_width, m_window_size.y - m_top_panel_height));
    ImGui::Begin("Window Panel", nullptr, m_window_flags);


    ImGui::Text("Main Monitor - %ix%i", m_screen_size.x, m_screen_size.y);

    // Draw Monitor Outline
    ImDrawList* draw_list = ImGui::GetWindowDrawList();
    Graphics::DrawFilledRectangleOutside(draw_list,
        m_monitor_params.x, m_monitor_params.y,
        m_monitor_params.w, m_monitor_params.h,
        Colours::monitor_colour, Colours::border_colour,
        2.0f, 10.0f);

    // Draw Trigger Boxes
    DrawTriggerBoxes(draw_list);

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

// --- State Loading / Saving ---
void MainWindow::LoadExistingTriggerBoxes() {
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