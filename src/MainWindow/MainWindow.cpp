//
// Created by Harry Skerritt on 19/10/2026.
//

#include "MainWindow.h"
#include <iostream>

MainWindow::MainWindow(const char *title, const Vector2Int size) : Window(title, size, true) { }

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
                m_second_window = std::make_unique<Window>("ATET - Overlay Window", Vector2Int{800, 600}, false);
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

void MainWindow::Render() {
    Window::Render();
    if (m_is_open) {
        SDL_GL_MakeCurrent(m_window, m_context);
        // Draw Calls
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


