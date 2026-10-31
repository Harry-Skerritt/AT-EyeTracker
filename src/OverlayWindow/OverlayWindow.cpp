//
// Created by Harry Skerritt on 31/10/2026.
//

#include "OverlayWindow.h"
#include "../ToolWindow/ToolWindow.h"
#include "../Graphics.h"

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
12414121434212124212
    ImDrawList* draw_list = ImGui::GetBackgroundDrawList();

    // Top Left
    Graphics::DrawFilledRectangle(
        draw_list,
        0, 0,
        m_imgui_io->DisplaySize.x / 2, m_imgui_io->DisplaySize.y / 2,
        IM_COL32(255, 0, 128, 100), IM_COL32(121, 0, 60, 100));

    // Top Right
    Graphics::DrawFilledRectangle(
        draw_list,
        m_imgui_io->DisplaySize.x / 2, 0,
        m_imgui_io->DisplaySize.x / 2, m_imgui_io->DisplaySize.y / 2,
        IM_COL32(128, 230, 18, 100), IM_COL32(55, 101, 8, 100));

    // Bottom Left
    Graphics::DrawFilledRectangle(
        draw_list,
        0, m_imgui_io->DisplaySize.y / 2,
        m_imgui_io->DisplaySize.x / 2, m_imgui_io->DisplaySize.y / 2,
        IM_COL32(230, 153, 18, 100), IM_COL32(91, 60, 8, 100));

    // Bottom Right
    Graphics::DrawFilledRectangle(
        draw_list,
        m_imgui_io->DisplaySize.x / 2, m_imgui_io->DisplaySize.y / 2,
        m_imgui_io->DisplaySize.x / 2, m_imgui_io->DisplaySize.y / 2,
        IM_COL32(179, 179, 230, 100), IM_COL32(20, 20, 85, 100));



    ImGui::End();
}


