//
// Created by Harry Skerritt on 31/10/2026.
//

#include "OverlayWindow.h"
#include <SDL3/SDL.h>

void OverlayWindow::MakeClickThrough(bool update) {
    // Todo: Implement

    if (!SDL_SetWindowOpacity(m_window, 0)) {
        std::cerr << "Error setting window opaicty: " << SDL_GetError() << std::endl;
    }
}

