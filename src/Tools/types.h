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

struct PosSize {
    float x;
    float y;
    float w;
    float h;

    PosSize(float x, float y, float w, float h) { this->x = x; this->y = y; this->w = w; this->h = h; }
};

struct PosSizeInt {
    int x;
    int y;
    int w;
    int h;

    PosSizeInt(int x, int y, int w, int h) { this->x = x; this->y = y; this->w = w; this->h = h; }
};

#endif //TYPES_H
