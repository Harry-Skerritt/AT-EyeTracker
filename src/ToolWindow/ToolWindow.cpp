//
// Created by Harry Skerritt on 31/10/2026.
//

#include "ToolWindow.h"
#include <iostream>
#include <SDL3/SDL.h>
#include <SDL3/SDL_opengl.h>
#include "imgui.h"
#include "../VirtualKeyboard/KeyMap.h"
#include "backends/imgui_impl_sdl3.h"
#include "backends/imgui_impl_opengl3.h"

ToolWindow::ToolWindow(const char *title, Vector2Int size, SharedState* shared_state)
    : Window(title, size, true, true), m_shared_state(shared_state)
{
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

    m_shared_state->tool_window_open = true;
}

ToolWindow::~ToolWindow() {
    m_shared_state->tool_window_open = false;
    Window::~Window();
}


void ToolWindow::HandleEvent(const SDL_Event &event) {
    Window::HandleEvent(event);
}

void ToolWindow::Update() {
    Window::Update();
}

void ToolWindow::DrawUI() {
    ImGui::SetNextWindowPos(ImVec2(0, 0));
    ImGui::SetNextWindowSize(ImVec2(m_imgui_io->DisplaySize.x, m_imgui_io->DisplaySize.y - 0));

    ImGuiWindowFlags window_flags = ImGuiWindowFlags_NoTitleBar |
        ImGuiWindowFlags_NoResize |
        ImGuiWindowFlags_NoMove |
        ImGuiWindowFlags_NoBringToFrontOnFocus;

    ImGui::Begin("ET - Tool Panel", nullptr, window_flags);


    if (ImGui::Combo("Top Left Key", &m_selected_tl, m_key_name_cache.data(), m_key_name_cache.size())) {
        m_shared_state->chosen_key_tl = m_key_list[m_selected_tl].keycode;

        std::cout << "Top Left Key Chosen: " << m_key_list[m_selected_tl].name
                  << " (Code: " << m_shared_state->chosen_key_tl << ")" << std::endl;
    };

    if (ImGui::Combo("Top Right Key", &m_selected_tr, m_key_name_cache.data(), m_key_name_cache.size())) {
        m_shared_state->chosen_key_tr = m_key_list[m_selected_tr].keycode;

        std::cout << "Top Right Key Chosen: " << m_key_list[m_selected_tr].name
                  << " (Code: " << m_shared_state->chosen_key_tr << ")" << std::endl;
    };

    if (ImGui::Combo("Bottom Left Key", &m_selected_bl, m_key_name_cache.data(), m_key_name_cache.size())) {
        m_shared_state->chosen_key_bl = m_key_list[m_selected_bl].keycode;

        std::cout << "Bottom Left Key Chosen: " << m_key_list[m_selected_bl].name
                  << " (Code: " << m_shared_state->chosen_key_bl << ")" << std::endl;
    };

    if (ImGui::Combo("Bottom Right Key", &m_selected_br, m_key_name_cache.data(), m_key_name_cache.size())) {
        m_shared_state->chosen_key_br = m_key_list[m_selected_br].keycode;

        std::cout << "Bottom Right Key Chosen: " << m_key_list[m_selected_br].name
                  << " (Code: " << m_shared_state->chosen_key_br << ")" << std::endl;
    };

    ImGui::End();
}

