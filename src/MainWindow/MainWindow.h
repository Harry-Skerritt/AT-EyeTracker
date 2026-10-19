//
// Created by Harry Skerritt on 19/10/2026.
//

#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include "../Window/Window.h"
#include <memory>

#include "../EyeTracker/EyeTracker.h"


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

};



#endif //MAINWINDOW_H
