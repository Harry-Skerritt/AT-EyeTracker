//
// Created by Harry Skerritt on 31/10/2026.
//

#ifndef OVERLAYWINDOW_H
#define OVERLAYWINDOW_H
#include "../Window/Window.h"
#include "../Tools/SharedState.h"



class OverlayWindow : public Window {
public:
    OverlayWindow(const char* title, Vector2Int size, SharedState* shared_state);
    ~OverlayWindow() override;

    void HandleEvent(const SDL_Event &event) override;
    void Update() override;
    void DrawUI() override;

private:
    SharedState* m_shared_state;

    // Platform Specific
    void MakeClickThrough(bool update = false);

    void DrawTriggerBoxes(ImDrawList* draw_list) const;
    void DrawCurrentGaze(ImDrawList* draw_list) const;

};



#endif //OVERLAYWINDOW_H
