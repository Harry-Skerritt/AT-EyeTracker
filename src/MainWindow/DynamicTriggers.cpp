//
// Created by Harry Skerritt on 01/12/2026.
//

#include "DynamicTriggers.h"
#include "BoxHelpers.h"
#include <iostream>

#include "../Tools/Colours.h"
#include "../Tools/Graphics.h"

DynamicTriggers::DynamicTriggers(SharedState* shared_state, const PosSize monitor_params, float monitor_scale)
    : m_shared_state(shared_state), m_monitor_params(monitor_params), m_monitor_scale_factor(monitor_scale)
{
    // Cursor Setup
    m_not_allowed_cursor = SDL_CreateSystemCursor(SDL_SYSTEM_CURSOR_NOT_ALLOWED);
    m_crosshair_cursor = SDL_CreateSystemCursor(SDL_SYSTEM_CURSOR_CROSSHAIR);
    m_default_cursor = SDL_CreateSystemCursor(SDL_SYSTEM_CURSOR_DEFAULT);
}

DynamicTriggers::~DynamicTriggers() {
    SDL_DestroyCursor(m_not_allowed_cursor);
    SDL_DestroyCursor(m_crosshair_cursor);
    SDL_DestroyCursor(m_default_cursor);
}

// Triggers
void DynamicTriggers::LoadTriggerBoxes() {
    m_trigger_boxes.clear();
    int i = 0;
    for (const auto& current : m_shared_state->trigger_boxes) {
        float x1 = (current.start_pos.x * m_monitor_scale_factor) + m_monitor_params.x;
        float y1 = (current.start_pos.y * m_monitor_scale_factor) + m_monitor_params.y;

        float x2 = (current.end_pos.x * m_monitor_scale_factor) + m_monitor_params.x;
        float y2 = (current.end_pos.y * m_monitor_scale_factor) + m_monitor_params.y;
        m_trigger_boxes.push_back({{ x1, y1}, { x2, y2}});
    }
}

std::vector<BoundingBox> DynamicTriggers::GetTriggerBoxes() const {
    std::vector<BoundingBox> result;

    if (m_monitor_scale_factor != 0.0f) {
        result.reserve(m_trigger_boxes.size());

        for (const auto& box : m_trigger_boxes) {
            float x1 = (box.start_pos.x - m_monitor_params.x) / m_monitor_scale_factor;
            float y1 = (box.start_pos.y - m_monitor_params.y) / m_monitor_scale_factor;

            float x2 = (box.end_pos.x - m_monitor_params.x) / m_monitor_scale_factor;
            float y2 = (box.end_pos.y - m_monitor_params.y) / m_monitor_scale_factor;

            result.push_back({{ x1, y1 }, { x2, y2 }});
        }
    }

    return result;
}


// Update
void DynamicTriggers::Update() {
    SDL_GetMouseState(&m_mouse_current_pos.x, &m_mouse_current_pos.y);

    m_should_draw_curr_box = false;
    if (!Math::IsInside(m_mouse_current_pos, m_monitor_params)) {
        SDL_SetCursor(m_default_cursor);
        return;
    }

    if (BoxHelpers::IsInsideAnyTriggerBox(m_mouse_current_pos, m_trigger_boxes)) {
        SDL_SetCursor(m_not_allowed_cursor);
        return;
    }

    SDL_SetCursor(m_crosshair_cursor);

    if (m_left_mouse_pressed && Math::IsInside(m_mouse_press_pos, m_monitor_params)) {
        if (BoxHelpers::IsInsideAnyTriggerBox(m_mouse_press_pos, m_trigger_boxes)) {
            SDL_SetCursor(m_not_allowed_cursor);
            m_legal_placement = false;
            return;
        }
        m_should_draw_curr_box = true;
    }
}

void DynamicTriggers::HandleEvents(const SDL_Event &event) {
    if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN && event.button.button == SDL_BUTTON_LEFT) {
        m_left_mouse_pressed = true;
        m_mouse_press_pos = { static_cast<float>(event.motion.x), static_cast<float>(event.motion.y) };
    }

    if (event.type == SDL_EVENT_MOUSE_BUTTON_UP && event.button.button == SDL_BUTTON_LEFT) {
        m_mouse_release_pos = { static_cast<float>(event.motion.x), static_cast<float>(event.motion.y) };
        m_left_mouse_pressed = false;

        if (Math::IsInside(m_mouse_press_pos, m_monitor_params) && m_legal_placement) {
            Vector2 end = Math::ClampInside(m_mouse_release_pos, m_monitor_params);

            Vector2 top_left = { std::min(m_mouse_press_pos.x, end.x), std::min(m_mouse_press_pos.y, end.y) };
            Vector2 bottom_right = { std::max(m_mouse_press_pos.x, end.x), std::max(m_mouse_press_pos.y, end.y) };

            m_trigger_boxes.push_back({ top_left, bottom_right });
            std::cout << "Added new trigger box" << std::endl;
            m_shared_state->trigger_boxes = GetTriggerBoxes();
        }

        ResetMouse();
    }

    if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN && event.button.button == SDL_BUTTON_RIGHT) {
        m_mouse_press_pos = { static_cast<float>(event.motion.x), static_cast<float>(event.motion.y) };
        if (BoxHelpers::IsInsideAnyTriggerBox(m_mouse_press_pos, m_trigger_boxes)) {
            int index = BoxHelpers::GetClickedBox(m_mouse_press_pos, m_trigger_boxes);
            if (index != -1) {
                m_trigger_boxes.erase(m_trigger_boxes.begin() + BoxHelpers::GetClickedBox(m_mouse_press_pos, m_trigger_boxes));
            }
        }
    }
}

// Render
void DynamicTriggers::DrawTriggerBoxes(ImDrawList *draw_list) const {
    for (int i = 0; i < m_trigger_boxes.size(); i++) {
        auto current = m_trigger_boxes[i];

        float width = current.end_pos.x - current.start_pos.x;
        float height = current.end_pos.y - current.start_pos.y;

        Graphics::DrawFilledRectangle(draw_list,
            current.start_pos, current.end_pos,
            Colours::trigger_box_colour, Colours::trigger_box_border_colour, 0.0f, 5.0f);

        std::string label = std::to_string(i+1);
        ImVec2 text_size = ImGui::CalcTextSize(label.c_str());

        float text_x = current.start_pos.x + (width - text_size.x) * 0.5f;
        float text_y = current.start_pos.y + (height - text_size.y) * 0.5f;
        draw_list->AddText(ImVec2(text_x, text_y), Colours::trigger_box_border_colour, label.c_str());
    }
}

void DynamicTriggers::DrawCurrentBox(ImDrawList *draw_list) {
    if (!m_should_draw_curr_box) return;

    m_legal_placement = true;
    ImU32 curr_colour = IM_COL32(255, 0, 255, 255);
    Vector2 current_end_pos = Math::ClampInside(m_mouse_current_pos, m_monitor_params);

    if (BoxHelpers::IsInsideAnyTriggerBox(m_mouse_current_pos, m_trigger_boxes)) {
        curr_colour = IM_COL32(255, 0, 0, 255);
        m_legal_placement = false;
        SDL_SetCursor(m_not_allowed_cursor);
    }

    Vector2 top_left = { std::min(m_mouse_press_pos.x, current_end_pos.x), std::min(m_mouse_press_pos.y, current_end_pos.y) };
    Vector2 bottom_right = { std::max(m_mouse_press_pos.x, current_end_pos.x), std::max(m_mouse_press_pos.y, current_end_pos.y) };

    Graphics::DrawFilledRectangle(draw_list,
        top_left, bottom_right,
        curr_colour, IM_COL32(0, 0, 0, 255));
}

// Helpers
void DynamicTriggers::ResetMouse() {
    m_mouse_press_pos = {-1.0f, -1.0f};
    m_mouse_current_pos = {-1.0f, -1.0f};
    m_mouse_release_pos = {-1.0f, -1.0f};
}