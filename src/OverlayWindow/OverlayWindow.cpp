//
// Created by Harry Skerritt on 31/10/2026.
//

#include "OverlayWindow.h"
#include "../ToolWindow/ToolWindow.h"

OverlayWindow::OverlayWindow(const char *title, Vector2Int size, SharedState *shared_state)
    : Window(title, size, true, true, true), m_shared_state(shared_state) {

    MakeClickThrough();
    // Todo: Add windows Mouse Click Through
}

OverlayWindow::~OverlayWindow() {
    Window::CloseWindow();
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

    ImGui::End();
}


