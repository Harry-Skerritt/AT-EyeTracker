//
// Created by Harry Skerritt on 31/10/2026.
//

#include "OverlayWindow.h"

#include "../Tools/Colours.h"
#include "../ToolWindow/ToolWindow.h"
#include "../Tools/Graphics.h"

OverlayWindow::OverlayWindow(const char *title, Vector2Int size, SharedState *shared_state)
    : Window(title, size, true, true, true), m_shared_state(shared_state) {

    MakeClickThrough();
    // Todo: Add windows Mouse Click Through
}

OverlayWindow::~OverlayWindow() {
    CloseWindow();
}


void OverlayWindow::HandleEvent(const SDL_Event &event) {
    Window::HandleEvent(event);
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

    ImGui::Text("%s", m_title);

    ImDrawList* draw_list = ImGui::GetBackgroundDrawList();

    // Draw Trigger Boxes
    for (const auto& current : m_shared_state->trigger_boxes) {
        float width = current.end_pos.x - current.start_pos.x;
        float height = current.end_pos.y - current.start_pos.y;

        Graphics::DrawFilledRectangle(
            draw_list,
            current.start_pos.x, current.start_pos.y,
            width, height,
            Colours::trigger_box_colour, IM_COL32(121, 0, 60, 100), 0.0f, 10.0f);
    }

    ImGui::End();
}


