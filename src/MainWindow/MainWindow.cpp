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
        for (const auto &key: m_key_list) {
            m_key_name_cache.push_back(key.name);
        }
    }

    m_selected_tl = KeyMap::GetIndexForKeycode(m_shared_state->chosen_key_tl);
    m_selected_tr = KeyMap::GetIndexForKeycode(m_shared_state->chosen_key_tr);
    m_selected_bl = KeyMap::GetIndexForKeycode(m_shared_state->chosen_key_bl);
    m_selected_br = KeyMap::GetIndexForKeycode(m_shared_state->chosen_key_br);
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
    /*
    if (event.type == SDL_EVENT_KEY_DOWN) {
        if (event.key.key == SDLK_T) {
            // This will eventually be the overlay
            if (!m_tool_window || !m_tool_window->WindowIsOpen()) {
                std::cout << "Opening second window..." << std::endl;
                try {
                    m_tool_window = std::make_unique<ToolWindow>("OcuKey - Settings", Vector2Int{1280, 720}, m_shared_state);
                } catch (std::exception &e) {
                    std::cout << e.what() << std::endl;
                }
            }
        }
    }
    */


}

void MainWindow::Update() {
    Window::Update();

    // Second Window
    if (m_tool_window && m_tool_window->WindowIsOpen()) {
        m_tool_window->Update();
        m_tool_window->Render();
    }

    if (m_tool_window && !m_tool_window->WindowIsOpen()) {
        m_tool_window.reset();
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
    if (ImGui::Combo("TL", &m_selected_tl, m_key_name_cache.data(), m_key_name_cache.size())) {
        m_shared_state->chosen_key_tl = m_key_list[m_selected_tl].keycode;
    }

    if (ImGui::Combo("TR", &m_selected_tr, m_key_name_cache.data(), m_key_name_cache.size())) {
        m_shared_state->chosen_key_tr = m_key_list[m_selected_tr].keycode;
    }

    if (ImGui::Combo("BL", &m_selected_bl, m_key_name_cache.data(), m_key_name_cache.size())) {
        m_shared_state->chosen_key_bl = m_key_list[m_selected_bl].keycode;
    }

    if (ImGui::Combo("BR", &m_selected_br, m_key_name_cache.data(), m_key_name_cache.size())) {
        m_shared_state->chosen_key_br = m_key_list[m_selected_br].keycode;
    }

    ImGui::End();
}

void MainWindow::DrawTopPanel() {
    m_left_panel_width = m_window_size.x - m_right_panel_width;
    ImGui::SetNextWindowPos(m_window_pos);
    ImGui::SetNextWindowSize(ImVec2(m_left_panel_width, m_top_panel_height));
    ImGui::Begin("Top Bar", nullptr, m_window_flags);
    ImGui::Text("OcuKey");
    ImGui::End();
}

void MainWindow::DrawMonitorPanel() {
    ImGui::SetNextWindowPos(ImVec2(m_window_pos.x, m_window_pos.y + m_top_panel_height));
    ImGui::SetNextWindowSize(ImVec2(m_left_panel_width, m_window_size.y - m_top_panel_height));
    ImGui::Begin("Window Panel", nullptr, m_window_flags);

    m_screen_size = ScreenHelpers::GetScreenSize();
    if (m_screen_size.x == -1 || m_screen_size.y == -1) {
        std::cerr << "Failed to get screen size... skipping monitor draw calls" << std::endl;
        return;
    }
    ImGui::Text("Main Monitor - %ix%i", m_screen_size.x, m_screen_size.y);

    // Draw Monitor Outline
    m_monitor_params.x = ((m_left_panel_width - (m_screen_size.x * 0.4f)) / 2);
    m_monitor_params.y = m_top_panel_height + 100.0f;
    m_monitor_params.w = (m_screen_size.x * 0.4f);
    m_monitor_params.h = (m_screen_size.y * 0.4f);

    ImDrawList* draw_list = ImGui::GetWindowDrawList();
    Graphics::DrawFilledRectangle(draw_list,
        m_monitor_params.x, m_monitor_params.y,
        m_monitor_params.w, m_monitor_params.h,
        Colours::monitor_colour, Colours::border_colour,
        2.0f, 10.0f);

    ImGui::End();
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