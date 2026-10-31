//
// Created by Harry Skerritt on 19/10/2026.
//

#include "MainWindow.h"
#include <iostream>
#include <SDL3/SDL.h>
#include <SDL3/SDL_opengl.h>
#include "imgui.h"
#include "backends/imgui_impl_sdl3.h"
#include "backends/imgui_impl_opengl3.h"

#include "../VirtualKeyboard/VirtualKeyboard.h"


MainWindow::MainWindow(const char *title, const Vector2Int size, SharedState* shared_state, EyeTracker* eye_tracker)
    : Window(title, size, true), m_shared_state(shared_state), m_eye_tracker(eye_tracker)
{
    m_curr_background_colour = m_default_background_colour;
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
    if (event.type == SDL_EVENT_KEY_DOWN) {
        if (event.key.key == SDLK_T) {
            // This will eventually be the overlay
            if (!m_tool_window || !m_tool_window->WindowIsOpen()) {
                std::cout << "Opening second window..." << std::endl;
                try {
                    m_tool_window = std::make_unique<ToolWindow>("ATET - Tool Window", Vector2Int{1280, 720}, m_shared_state);
                } catch (std::exception &e) {
                    std::cout << e.what() << std::endl;
                }
            }
        }
    }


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
    ImGui::SetNextWindowPos(ImVec2(0, 0));
    ImGui::SetNextWindowSize(ImVec2(m_imgui_io->DisplaySize.x, m_imgui_io->DisplaySize.y - 0));

    ImGuiWindowFlags window_flags = ImGuiWindowFlags_NoTitleBar |
        ImGuiWindowFlags_NoResize |
        ImGuiWindowFlags_NoMove |
        ImGuiWindowFlags_NoBringToFrontOnFocus;


    ImGui::PushStyleColor(ImGuiCol_WindowBg, m_curr_background_colour);
    ImGui::Begin("Eye Tracker", nullptr, window_flags);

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


    ImGui::End();
    ImGui::PopStyleColor();
}

bool MainWindow::HasOpenSubWindow() const {
    return m_tool_window != nullptr && m_tool_window->WindowIsOpen();
}


