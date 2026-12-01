//
// Created by Harry Skerritt on 01/12/2026.
//

#ifndef MACHELPERS_H
#define MACHELPERS_H

#if defined(__APPLE__)
struct SDL_Window;

void SetMainWindowLevel(SDL_Window* window, bool overlay_shown);
void SetWorkingDir();
#endif

#endif //MACHELPERS_H
