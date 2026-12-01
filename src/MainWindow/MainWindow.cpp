//
// Created by Harry Skerritt on 19/10/2026.
//

#include "MainWindow.h"

#include "../MenuBar/ShortcutKeys.h"
#include "../Tools/Graphics.h"
#include "../Tools/Math.h"

MainWindow::MainWindow(const char *title, const Vector2Int size, SharedState* shared_state, EyeTracker* eye_tracker)
    : Window(title, size, true), m_shared_state(shared_state), m_eye_tracker(eye_tracker)
{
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

    // Menu Bar Setup
    m_menu_bar = new MenuBar(m_shared_state, this);

    // Dynamic Trigger Setup
    m_monitor_triggers = new DynamicTriggers(m_shared_state, m_monitor_params, m_monitor_scale_factor);
    m_monitor_triggers->LoadTriggerBoxes();
    m_monitor_triggers->LoadKeyBinds();
}

MainWindow::~MainWindow() {
    CloseWindow();
}

void MainWindow::HandleEvent(const SDL_Event &event) {
    Window::HandleEvent(event);

    if (m_menu_bar)m_menu_bar->HandleEvents(event);
    if (m_monitor_triggers) m_monitor_triggers->HandleEvents(event);

    if (event.type == SDL_EVENT_QUIT) {
        m_shared_state->quit_requested = true;
        return;
    }

    if (event.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED &&
        m_target_id != 0 &&
        m_target_id == GetWindowID()
    ) {
        m_shared_state->quit_requested = true;
    }
}

void MainWindow::Update() {
    Window::Update();
    m_menu_bar->Update();

    m_monitor_triggers->Update();
}


void MainWindow::DrawUI() {
    m_menu_bar->DrawMenuBar(m_ui_font);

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

    if (m_shared_state && m_shared_state->open_save_modal) {
        ImGui::OpenPopup("Unsaved Changes");
        m_shared_state->open_save_modal = false;
        m_shared_state->in_modal = true;
    }

    RenderSavePopup();
    ImGui::PopStyleColor();
}

// --- Panels ---
void MainWindow::DrawKeybindPanel() {
    ImGui::SetNextWindowPos(ImVec2(m_window_pos.x + m_window_size.x - m_right_panel_width, m_window_pos.y));
    ImGui::SetNextWindowSize(ImVec2(m_right_panel_width, m_window_size.y));
    ImGui::Begin("Keybind Panel", nullptr, m_window_flags);

    ImGui::Text("Keybinds");

    m_monitor_triggers->DrawKeybinds();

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
    m_monitor_triggers->DrawTriggerBoxes(m_monitor_draw_list);
    m_monitor_triggers->DrawCurrentBox(m_monitor_draw_list);

    ImGui::End();
}

// --- Popups ---
void MainWindow::RenderSavePopup() {
    ImVec2 center = ImGui::GetMainViewport()->GetCenter();
    ImGui::SetNextWindowPos(center, ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));

    if (ImGui::BeginPopupModal("Unsaved Changes", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
        if (!m_shared_state) {
            ImGui::CloseCurrentPopup();
            ImGui::EndPopup();
            return;
        }

        const char* label_text = m_shared_state->pending_quit
            ? "You have unsaved changes. Save before quitting?"
            : "You have unsaved changes. Save before continuing?";

        ImGui::Text("%s", label_text);
        ImGui::Separator();

        const char* button_1_name = m_shared_state->pending_quit ? "Save & Quit" : "Save";
        if (ImGui::Button(button_1_name, ImVec2(120, 0))) {
            if (m_menu_bar) m_menu_bar->SaveConfig();
            ImGui::CloseCurrentPopup();
        }
        ImGui::SameLine();
        if (ImGui::Button("Discard", ImVec2(120, 0))) {
            m_shared_state->unsaved = false;
            m_shared_state->in_modal = false;
            if (m_shared_state->pending_quit) m_shared_state->quit_requested = true;
            ImGui::CloseCurrentPopup();
            if (m_menu_bar) m_menu_bar->ContinuePendingAction();
        }
        ImGui::SameLine();
        if (ImGui::Button("Cancel", ImVec2(120, 0))) {
            m_shared_state->in_modal = false;
            m_shared_state->pending_quit = false;
            ImGui::CloseCurrentPopup();
        }

        ImGui::EndPopup();
    }
}
