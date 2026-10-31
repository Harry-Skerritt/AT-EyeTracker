//
// Created by Harry Skerritt on 31/10/2026.
//

#ifndef GRAPHICS_H
#define GRAPHICS_H
#include "imgui.h"

namespace Graphics {
    static void DrawRectangle(
    ImDrawList* draw_list,
    ImVec2 p_min, ImVec2 p_max,
    ImU32 border_colour,
    float rounding = 0.0f,
    float thickness = 1.0f
) {

        draw_list->AddRect(p_min, p_max, border_colour, rounding, ImDrawFlags_None, thickness);
    }

    static void DrawRectangle(
        ImDrawList* draw_list,
        float x, float y,
        float w, float h,
        ImU32 border_colour,
        float rounding = 0.0f,
        float thickness = 1.0f
    ) {
        ImVec2 p_min = { x, y };
        ImVec2 p_max = { x + w, y + h };
        DrawRectangle(draw_list, p_min, p_max, border_colour, rounding, thickness);
    }

    static void DrawFilledRectangle(
        ImDrawList* draw_list,
        ImVec2 p_min, ImVec2 p_max,
        ImU32 fill_colour,
        ImU32 border_colour,
        float rounding = 0.0f,
        float thickness = 1.0f)
    {
        draw_list->AddRectFilled(p_min, p_max, fill_colour, rounding);

        if (thickness > 0.0f) {
            draw_list->AddRect(p_min, p_max, border_colour, rounding, ImDrawFlags_None, thickness);
        }
    }

    static void DrawFilledRectangle(
        ImDrawList* draw_list,
        float x, float y,
        float w, float h,
        ImU32 fill_colour,
        ImU32 border_colour,
        float rounding = 0.0f,
        float thickness = 1.0f)
    {
        ImVec2 p_min = { x, y };
        ImVec2 p_max = { x + w, y + h };
        DrawFilledRectangle(draw_list, p_min, p_max, fill_colour, border_colour, rounding, thickness);
    }

}

#endif //GRAPHICS_H
