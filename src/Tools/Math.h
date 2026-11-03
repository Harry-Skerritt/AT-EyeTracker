//
// Created by Harry Skerritt on 03/11/2026.
//

#ifndef MATH_H
#define MATH_H

#include "types.h"

namespace Math {
    static bool IsInside(const Vector2 point, const PosSize bounds) {
        if ((point.x > bounds.x && point.x < (bounds.x + bounds.w)) &&
            (point.y > bounds.y && point.y < (bounds.y + bounds.h)))
        {
            return true;
        }
        return false;
    }

    static bool IsInside(const Vector2Int point, const PosSize bounds) {
        const auto float_point = Vector2(static_cast<float>(point.x), static_cast<float>(point.y));
        return IsInside(float_point, bounds);
    }

    static bool IsInside(const Vector2 point, const BoundingBox bounds) {
        const float width = bounds.end_pos.x - bounds.start_pos.x;
        const float height = bounds.end_pos.y - bounds.start_pos.y;

        const PosSize pos_size = { bounds.start_pos.x, bounds.start_pos.y, width, height };

        return IsInside(point, pos_size);
    }

    static bool IsInside(const Vector2Int point, const BoundingBox bounds) {
        const auto float_point = Vector2(static_cast<float>(point.x), static_cast<float>(point.y));
        return IsInside(float_point, bounds);
    }

}

#endif //MATH_H
