//
// Created by Harry Skerritt on 01/11/2026.
//

#ifndef COLOURS_H
#define COLOURS_H
#include "imgui.h"

namespace Colours {
    const static ImU32 background_colour = IM_COL32(43, 32, 53, 255);
    const static ImU32 border_colour = IM_COL32(20, 20, 20, 255);
    const static ImU32 monitor_colour = IM_COL32(90, 60, 100, 255);
    const static ImU32 trigger_box_colour = IM_COL32(129, 96, 159, 153);
    const static ImU32 trigger_box_overlay_colour = IM_COL32(129, 96, 159, 40);
    const static ImU32 trigger_box_border_colour = IM_COL32(77, 58, 95, 255);
    const static ImU32 trigger_box_border_overlay_colour = IM_COL32(77, 58, 95, 40);
    const static ImU32 overlay_text_colour = IM_COL32(95, 28, 103, 128);
}

#endif //COLOURS_H
