//
// Created by Harry Skerritt on 31/10/2026.
//

#include "OverlayWindow.h"

#include "../Tools/Colours.h"
#include "../Tools/Graphics.h"

OverlayWindow::OverlayWindow(const char *title, Vector2Int size, SharedState *shared_state)
    : Window(title, size, true, true, true), m_shared_state(shared_state) {

    MakeClickThrough();
}

OverlayWindow::~OverlayWindow() {
    CloseWindow();
}


void OverlayWindow::HandleEvent(const SDL_Event &event) {
    Window::HandleEvent(event);
    if (m_target_id != 0 && m_target_id == GetWindowID()) {
        if (event.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED || event.type == SDL_EVENT_QUIT) {
            m_shared_state->quit_requested = true;
        }
    }
}

void OverlayWindow::Update() {
    Window::Update();
    MakeClickThrough(true);
}

void OverlayWindow::DrawUI() {
    ImGui::SetNextWindowPos(ImVec2(0, 0));
    ImGui::SetNextWindowSize(ImVec2(m_imgui_io->DisplaySize.x, m_imgui_io->DisplaySize.y - 0));

    ImGuiWindowFlags window_flags = ImGuiWindowFlags_NoTitleBar |
        ImGuiWindowFlags_NoResize |
        ImGuiWindowFlags_NoMove |
        ImGuiWindowFlags_NoBringToFrontOnFocus |
        ImGuiWindowFlags_NoBackground |
        ImGuiWindowFlags_NoMouseInputs |
        ImGuiWindowFlags_NoNavFocus |
        ImGuiWindowFlags_NoNavInputs;

    ImGui::SetNextWindowBgAlpha(0.0f);
    ImGui::Begin("ET - Overlay", nullptr, window_flags);
    ImDrawList* draw_list = ImGui::GetBackgroundDrawList();

    DrawTriggerBoxes(draw_list);
    DrawCurrentGaze(draw_list);

    ImGui::End();
}

void OverlayWindow::DrawTriggerBoxes(ImDrawList *draw_list) const {
    for (int i = 0; i < m_shared_state->trigger_boxes.size(); i++) {
        auto current = m_shared_state->trigger_boxes[i];

        float width = current.end_pos.x - current.start_pos.x;
        float height = current.end_pos.y - current.start_pos.y;

        Graphics::DrawFilledRectangle(draw_list,
    current.start_pos, current.end_pos,
    Colours::trigger_box_overlay_colour, Colours::trigger_box_border_overlay_colour,
    0.0f, 10.0f);

        ImGui::PushFont(m_maple_sans);
        std::string label = std::to_string(i+1);
        ImVec2 text_size = ImGui::CalcTextSize(label.c_str());

        float text_x = current.start_pos.x + (width - text_size.x) * 0.5f;
        float text_y = current.start_pos.y + (height - text_size.y) * 0.5f;
        draw_list->AddText(ImVec2(text_x, text_y), Colours::overlay_text_colour, label.c_str());
        ImGui::PopFont();
    }
}

void OverlayWindow::DrawCurrentGaze(ImDrawList *draw_list) const {
    if (m_shared_state->last_gaze.x != -1 && m_shared_state->last_gaze.y != -1) {
        ImVec2 point_centre = ImVec2(static_cast<float>(m_shared_state->last_gaze.x), static_cast<float>(m_shared_state->last_gaze.y));
        float radius = 25.0f;

        draw_list->AddCircle(point_centre, radius, Colours::trigger_box_border_colour, 0, 2.0f);
        draw_list->AddCircleFilled(point_centre, radius, Colours::trigger_box_colour, 0);
    }
}




