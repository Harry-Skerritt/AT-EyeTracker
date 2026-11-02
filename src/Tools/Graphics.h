//
// Created by Harry Skerritt on 31/10/2026.
//

#ifndef GRAPHICS_H
#define GRAPHICS_H
#include "imgui.h"

namespace Graphics {
    // Draw Rectangle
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

    static void DrawRectangle(
        ImDrawList* draw_list,
        Vector2 p_min, Vector2 p_max,
        ImU32 border_colour,
        float rounding = 0.0f,
        float thickness = 1.0f)
    {
        ImVec2 min = { p_min.x, p_min.y };
        ImVec2 max = { p_max.x, p_max.y };
        DrawRectangle(draw_list, min, max, border_colour, rounding, thickness);
    }

    // Draw Filled Rectangle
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

    static void DrawFilledRectangle(
        ImDrawList* draw_list,
        Vector2 p_min, Vector2 p_max,
        ImU32 fill_colour,
        ImU32 border_colour,
        float rounding = 0.0f,
        float thickness = 1.0f)
    {
        ImVec2 min = { p_min.x, p_min.y };
        ImVec2 max = { p_max.x, p_max.y };
        DrawFilledRectangle(draw_list, min, max, fill_colour, border_colour, rounding, thickness);
    }



    // DrawFilledRectangleOutside
    static void DrawFilledRectangleOutside(
        ImDrawList* draw_list,
        ImVec2 p_min, ImVec2 p_max,
        ImU32 fill_colour,
        ImU32 border_colour,
        float rounding = 0.0f,
        float thickness = 1.0f)
    {
        ImVec2 min = { p_min.x - thickness, p_min.y - thickness };
        ImVec2 max = { p_max.x + thickness, p_max.y + thickness };
        DrawFilledRectangle(draw_list, min, max, fill_colour, border_colour, rounding, thickness);
    }

    static void DrawFilledRectangleOutside(
        ImDrawList* draw_list,
        float x, float y,
        float w, float h,
        ImU32 fill_colour,
        ImU32 border_colour,
        float rounding = 0.0f,
        float thickness = 1.0f)
    {
        ImVec2 p_min = { x - thickness, y - thickness };
        ImVec2 p_max = { (x + w) + thickness, (y + h) + thickness };
        DrawFilledRectangle(draw_list, p_min, p_max, fill_colour, border_colour, rounding, thickness);
    }

    static void DrawFilledRectangleOutside(
        ImDrawList* draw_list,
        Vector2 p_min, Vector2 p_max,
        ImU32 fill_colour,
        ImU32 border_colour,
        float rounding = 0.0f,
        float thickness = 1.0f)
    {
        ImVec2 min = { p_min.x - thickness, p_min.y - thickness };
        ImVec2 max = { p_max.x + thickness, p_max.y + thickness };
        DrawFilledRectangle(draw_list, min, max, fill_colour, border_colour, rounding, thickness);
    }

}

namespace ScreenHelpers {
    static Vector2Int GetScreenSize() {
        Vector2Int screen_size = Vector2Int(-1, -1);
        SDL_DisplayID display_id = SDL_GetPrimaryDisplay();
        if (display_id != 0) {
            const SDL_DisplayMode* mode = SDL_GetDesktopDisplayMode(display_id);
            if (mode) {
                screen_size.x = mode->w;
                screen_size.y = mode->h;
                return screen_size;
            }
        }

        SDL_Log("Failed to get screen size: %s", SDL_GetError());
        return screen_size;
    }
}

#endif //GRAPHICS_H
