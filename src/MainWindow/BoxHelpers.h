//
// Created by Harry Skerritt on 01/12/2026.
//

#ifndef BOXHELPERS_H
#define BOXHELPERS_H
#pragma once
#include "../Tools/Math.h"
#include <vector>

namespace BoxHelpers {
    static inline bool IsInsideAnyTriggerBox(const Vector2 &pos, const std::vector<BoundingBox> &trigger_boxes) {
        for (const auto& box : trigger_boxes) {
            float w = box.end_pos.x - box.start_pos.x;
            float h = box.end_pos.y - box.start_pos.y;
            if (Math::IsInside(pos, { box.start_pos.x, box.start_pos.y, w, h })) {
                return true;
            }
        }
        return false;
    }

    static inline int GetClickedBox(const Vector2 &pos, const std::vector<BoundingBox> &trigger_boxes) {
        for (int i = 0; i < trigger_boxes.size(); i++) {
            auto box = trigger_boxes[i];
            float w = box.end_pos.x - box.start_pos.x;
            float h = box.end_pos.y - box.start_pos.y;
            if (Math::IsInside(pos, { box.start_pos.x, box.start_pos.y, w, h })) {
                return i;
            }
        }
        return -1;
    }

}

#endif //BOXHELPERS_H
