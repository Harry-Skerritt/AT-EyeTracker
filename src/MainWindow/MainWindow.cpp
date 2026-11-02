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

    m_left_panel_width = size.x - m_right_panel_width;

    m_monitor_params.x = ((m_left_panel_width - (m_screen_size.x * m_monitor_scale_factor)) / 2);
    m_monitor_params.y = m_top_panel_height + 100.0f;
    m_monitor_params.w = (m_screen_size.x * m_monitor_scale_factor);
    m_monitor_params.h = (m_screen_size.y * m_monitor_scale_factor);

    // Key Binds
    m_selected_tl = KeyMap::GetIndexForKeycode(m_shared_state->chosen_key_tl);
    m_selected_tr = KeyMap::GetIndexForKeycode(m_shared_state->chosen_key_tr);
    m_selected_bl = KeyMap::GetIndexForKeycode(m_shared_state->chosen_key_bl);
    m_selected_br = KeyMap::GetIndexForKeycode(m_shared_state->chosen_key_br);

    // Trigger Boxes
    LoadExistingTriggerBoxes();
}

MainWindow::~MainWindow() {
    CloseWindow();
}

void MainWindow::HandleEvent(const SDL_Event &event) {
    Window::HandleEvent(event);

    if (m_tool_window && m_tool_window->WindowIsOpen()) {
        m_tool_window->HandleEvent(event);
    }
    if (event.type == SDL_EVENT_QUIT) {
        CloseWindow();

        if (m_tool_window) {
            m_tool_window->CloseWindow();
        }
    }


}

void MainWindow::Update() {
    Window::Update();

    // Second Window
    if (m_tool_window) {
        if (m_tool_window->WindowIsOpen()) {
            m_tool_window->Update();
            m_tool_window->Render();
        } else {
            m_tool_window.reset();
        }
    }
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

bool MainWindow::HasOpenSubWindow() const {
    return m_tool_window != nullptr && m_tool_window->WindowIsOpen();
}

void MainWindow::DrawKeybindPanel() {
    ImGui::SetNextWindowPos(ImVec2(m_window_pos.x + m_window_size.x - m_right_panel_width, m_window_pos.y));
    ImGui::SetNextWindowSize(ImVec2(m_right_panel_width, m_window_size.y));
    ImGui::Begin("Keybind Panel", nullptr, m_window_flags);

    ImGui::Text("Keybinds");
    if (ImGui::Combo("1", &m_selected_tl, m_key_name_cache.data(), m_key_name_cache.size())) {
        m_shared_state->chosen_key_tl = m_key_list[m_selected_tl].keycode;
    }

    if (ImGui::Combo("2", &m_selected_tr, m_key_name_cache.data(), m_key_name_cache.size())) {
        m_shared_state->chosen_key_tr = m_key_list[m_selected_tr].keycode;
    }

    if (ImGui::Combo("3", &m_selected_bl, m_key_name_cache.data(), m_key_name_cache.size())) {
        m_shared_state->chosen_key_bl = m_key_list[m_selected_bl].keycode;
    }

    if (ImGui::Combo("4", &m_selected_br, m_key_name_cache.data(), m_key_name_cache.size())) {
        m_shared_state->chosen_key_br = m_key_list[m_selected_br].keycode;
    }

    ImGui::End();
}

void MainWindow::DrawTopPanel() {
    ImGui::SetNextWindowPos(m_window_pos);
    ImGui::SetNextWindowSize(ImVec2(m_left_panel_width, m_top_panel_height));
    ImGui::Begin("Top Bar", nullptr, m_window_flags);
    ImGui::Text("OcuKey");
    ImGui::End();
}

// --- Monitor Panel ---
void MainWindow::DrawMonitorPanel() {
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

void MainWindow::LoadExistingTriggerBoxes() {
    for (const auto& current : m_shared_state->trigger_boxes) {
        float x1 = (current.start_pos.x * m_monitor_scale_factor) + m_monitor_params.x;
        float y1 = (current.start_pos.y * m_monitor_scale_factor) + m_monitor_params.y;

        float x2 = (current.end_pos.x * m_monitor_scale_factor) + m_monitor_params.x;
        float y2 = (current.end_pos.y * m_monitor_scale_factor) + m_monitor_params.y;
        m_trigger_boxes.push_back({{ x1, y1}, { x2, y2}});
    }
}


    /*
    if (m_eye_tracker && m_eye_tracker->GetListener() && !m_shared_state->tool_window_open) {
        auto listener = m_eye_tracker->GetListener();

        if (listener->IsReceivingData()) {

            // Update Tracking State
            if (m_shared_state->is_tracking != listener->IsReceivingData()) {
                m_shared_state->is_tracking = listener->IsReceivingData();
            }

            Vector2Int gaze = listener->GetLatestGaze();

            if (gaze.x <= (1920/2) && gaze.y <= (1080/2)) {
                if (m_curr_looking_at != LookingAt::TOP_LEFT) {
                    m_curr_looking_at = LookingAt::TOP_LEFT;

                    m_looking_at_str = "Looking at Top Left";
                    m_curr_background_colour = m_top_left_colour;
                    VirtualKeyboard::TypeKeycode(m_shared_state->chosen_key_tl);
                }
            }
            else if (gaze.x <= (1920/2) && gaze.y >= (1080/2)) {
                if (m_curr_looking_at != LookingAt::BOTTOM_LEFT) {
                    m_curr_looking_at = LookingAt::BOTTOM_LEFT;

                    m_looking_at_str = "Looking at Bottom Left";
                    m_curr_background_colour = m_btm_left_colour;
                    VirtualKeyboard::TypeKeycode(m_shared_state->chosen_key_bl);
                }
            }
            else if (gaze.x >= (1920/2) && gaze.y <= (1080/2)) {
                if (m_curr_looking_at != LookingAt::TOP_RIGHT) {
                    m_curr_looking_at = LookingAt::TOP_RIGHT;

                    m_looking_at_str = "Looking at Top Right ";
                    m_curr_background_colour = m_top_right_colour;
                    VirtualKeyboard::TypeKeycode(m_shared_state->chosen_key_tr);
                }
            }
            else if (gaze.x >= (1920/2) && gaze.y >= (1080/2)) {
                if (m_curr_looking_at != LookingAt::BOTTOM_RIGHT) {
                    m_curr_looking_at = LookingAt::BOTTOM_RIGHT;

                    m_looking_at_str = "Looking at Bottom Right";
                    m_curr_background_colour = m_btm_right_colour;
                    VirtualKeyboard::TypeKeycode(m_shared_state->chosen_key_br);
                }
            }

            ImGui::PushFont(m_maple_sans);

            // Centre Text
            ImVec2 windowSize = ImGui::GetWindowSize();
            ImVec2 textSize = ImGui::CalcTextSize(m_looking_at_str.c_str());
            float posX = (windowSize.x - textSize.x) * 0.5f;
            float posY = (windowSize.y - textSize.y) * 0.5f;
            ImGui::SetCursorPos(ImVec2(posX, posY));
            ImGui::TextColored(ImVec4(0, 0, 0, 1), "%s", m_looking_at_str.c_str());

            ImGui::PopFont();
        } else {
            m_curr_looking_at = LookingAt::NONE;
            ImGui::TextColored(ImVec4(1, 0, 0, 1), "No Tracking Data");
        }
    }
    */