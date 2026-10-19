//
// Created by Harry Skerritt on 19/10/2026.
//

#ifndef TYPES_H
#define TYPES_H

struct Vector2Int {
    int x;
    int y;

    Vector2Int(int x, int y) { this->x = x; this->y = y; }
};

struct Vector2 {
    float x;
    float y;

    Vector2(float x, float y) { this->x = x; this->y = y; }
};

#endif //TYPES_H
