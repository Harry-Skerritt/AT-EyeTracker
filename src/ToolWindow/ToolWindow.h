//
// Created by Harry Skerritt on 31/10/2026.
//

#ifndef TOOLWINDOW_H
#define TOOLWINDOW_H
#include "../Tools/SharedState.h"
#include "../VirtualKeyboard/KeyMap.h"
#include "../Window/Window.h"


class ToolWindow : public Window {
public:
    ToolWindow(const char* title, Vector2Int size, SharedState* shared_state);
    ~ToolWindow() override;

    void HandleEvent(const SDL_Event &event) override;
    void Update() override;
    void DrawUI() override;

private:
    SharedState* m_shared_state;
    std::vector<KeyMapping> m_key_list;
    std::vector<const char *> m_key_name_cache;

    int m_selected_tl = 0;
    int m_selected_tr = 0;
    int m_selected_bl = 0;
    int m_selected_br = 0;
};



#endif //TOOLWINDOW_H
