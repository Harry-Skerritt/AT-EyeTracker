//
// Created by Harry Skerritt on 19/10/2026.
//

#include "MainWindow.h"
#include <iostream>
#include <SDL3/SDL.h>
#include <SDL3/SDL_opengl.h>
#include "imgui.h"
#include "../VirtualKeyboard/VirtualKeyboard.h"
#include "backends/imgui_impl_sdl3.h"
#include "backends/imgui_impl_opengl3.h"

MainWindow::MainWindow(const char *title, const Vector2Int size) : Window(title, size, true) {
    m_curr_background_colour = m_default_background_colour;
}

void MainWindow::HandleEvent(const SDL_Event &event) {
    Window::HandleEvent(event);

    if (m_second_window && m_second_window->WindowIsOpen()) {
        m_second_window->HandleEvent(event);
    }
    if (event.type == SDL_EVENT_QUIT) {
        CloseWindow();

        if (m_second_window) {
            m_second_window->CloseWindow();
        }
    }
    if (event.type == SDL_EVENT_KEY_DOWN) {
        if (event.key.key == SDLK_SPACE) {
            // This will eventually be the overlay
            if (!m_second_window || !m_second_window->WindowIsOpen()) {
                std::cout << "Opening second window..." << std::endl;
                try {
                    m_second_window = std::make_unique<Window>("ATET - Overlay Window", Vector2Int{800, 600}, false);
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
    if (m_second_window && m_second_window->WindowIsOpen()) {
        m_second_window->Update();
    }

    if (m_second_window && !m_second_window->WindowIsOpen()) {
        m_second_window.reset();
    }


}

void MainWindow::Render(EyeTracker* eye_tracker) {
    Window::Render();
    if (m_is_open) {
        SDL_GL_MakeCurrent(m_window, m_context);

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplSDL3_NewFrame();
        ImGui::NewFrame();

        ImGui::SetNextWindowPos(ImVec2(0, 0));
        ImGui::SetNextWindowSize(ImVec2(m_imgui_io->DisplaySize.x, m_imgui_io->DisplaySize.y - 0));

        ImGuiWindowFlags window_flags = ImGuiWindowFlags_NoTitleBar |
                                            ImGuiWindowFlags_NoResize |
                                            ImGuiWindowFlags_NoMove |
                                            ImGuiWindowFlags_NoBringToFrontOnFocus;


        ImGui::PushStyleColor(ImGuiCol_WindowBg, m_curr_background_colour);
        ImGui::Begin("Eye Tracker", nullptr, window_flags);

        if (eye_tracker && eye_tracker->GetListener()) {
            auto listener = eye_tracker->GetListener();

            if (listener->IsReceivingData()) {
                Vector2Int gaze = listener->GetLatestGaze();

                if (gaze.x <= (1920/2) && gaze.y <= (1080/2)) {
                    if (m_curr_looking_at != LookingAt::TOP_LEFT) {
                        m_curr_looking_at = LookingAt::TOP_LEFT;

                        m_looking_at_str = "Looking at Top Left";
                        m_curr_background_colour = m_top_left_colour;
                        VirtualKeyboard::TypeCharacter('1');
                    }
                }
                else if (gaze.x <= (1920/2) && gaze.y >= (1080/2)) {
                    if (m_curr_looking_at != LookingAt::BOTTOM_LEFT) {
                        m_curr_looking_at = LookingAt::BOTTOM_LEFT;

                        m_looking_at_str = "Looking at Bottom Left";
                        m_curr_background_colour = m_btm_left_colour;
                        VirtualKeyboard::TypeCharacter('2');
                    }
                }
                else if (gaze.x >= (1920/2) && gaze.y <= (1080/2)) {
                    if (m_curr_looking_at != LookingAt::TOP_RIGHT) {
                        m_curr_looking_at = LookingAt::TOP_RIGHT;

                        m_looking_at_str = "Looking at Top Right ";
                        m_curr_background_colour = m_top_right_colour;
                        VirtualKeyboard::TypeCharacter('3');
                    }
                }
                else if (gaze.x >= (1920/2) && gaze.y >= (1080/2)) {
                    if (m_curr_looking_at != LookingAt::BOTTOM_RIGHT) {
                        m_curr_looking_at = LookingAt::BOTTOM_RIGHT;

                        m_looking_at_str = "Looking at Bottom Right";
                        m_curr_background_colour = m_btm_right_colour;
                        VirtualKeyboard::TypeCharacter('4');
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
                ImGui::TextColored(ImVec4(1, 0, 0, 1), "No Tracking Data");
            }
        }


        ImGui::End();
        ImGui::PopStyleColor();
        ImGui::Render();

        glViewport(0, 0, (int)ImGui::GetIO().DisplaySize.x, (int)ImGui::GetIO().DisplaySize.y);
        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        SDL_GL_SwapWindow(m_window);
    }


    // Second Window
    if (m_second_window && m_second_window->WindowIsOpen()) {
        m_second_window->Render();
    }
}

bool MainWindow::HasOpenSubWindow() const {
    return m_second_window != nullptr && m_second_window->WindowIsOpen();
}


