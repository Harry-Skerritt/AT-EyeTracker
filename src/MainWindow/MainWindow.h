//
// Created by Harry Skerritt on 19/10/2026.
//

#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include "../Window/Window.h"
#include <memory>

#include "../EyeTracker/EyeTracker.h"

// TEMP
enum class LookingAt {
    TOP_LEFT,
    TOP_RIGHT,
    BOTTOM_LEFT,
    BOTTOM_RIGHT,
};

class MainWindow : public Window {
public:
    MainWindow(const char* title, Vector2Int size);
    ~MainWindow() override = default;

    void HandleEvent(const SDL_Event &event) override;
    void Update() override;
    void Render(EyeTracker* eye_tracker);

    bool HasOpenSubWindow() const;

private:
    std::unique_ptr<Window> m_second_window = nullptr;

    LookingAt m_curr_looking_at;
    std::string m_looking_at_str;

    // Debug Window Colours
    ImVec4 m_curr_background_colour;
    ImVec4 m_default_background_colour = ImVec4(0.42, 0.42, 0.42, 1.0);

    ImVec4 m_top_left_colour = ImVec4(1.0, 0.0, 0.5, 1.0);
    ImVec4 m_top_right_colour = ImVec4(0.5, 0.9, 0.07, 1.0);
    ImVec4 m_btm_left_colour = ImVec4(0.9, 0.6, 0.07, 1.0);
    ImVec4 m_btm_right_colour = ImVec4(0.07, 0.7, 0.9, 1.0);

};



#endif //MAINWINDOW_H
