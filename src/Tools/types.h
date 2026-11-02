//
// Created by Harry Skerritt on 19/10/2026.
//

#ifndef TYPES_H
#define TYPES_H

// Vector2Int
struct Vector2Int {
    int x;
    int y;

    Vector2Int(int x, int y) { this->x = x; this->y = y; }

    bool operator<(const Vector2Int &other) const {
        return (x < other.x) && (y < other.y);
    }

    bool operator>(const Vector2Int &other) const {
       return (x > other.x) && (y > other.y);
    }

    bool operator==(const Vector2Int &other) const {
        return x == other.x && y == other.y;
    }

    bool operator!=(const Vector2Int &other) const {
        return x != other.x || y != other.y;
    }
};

// Vector 2
struct Vector2 {
    float x;
    float y;

    Vector2(float x, float y) { this->x = x; this->y = y; }

    bool operator<(const Vector2 &other) const {
        return (x < other.x) && (y < other.y);
    }

    bool operator>(const Vector2 &other) const {
       return (x > other.x) && (y > other.y);
    }

    bool operator==(const Vector2 &other) const {
        return x == other.x && y == other.y;
    }

    bool operator!=(const Vector2 &other) const {
        return x != other.x || y != other.y;
    }

};

// Pos Size
struct PosSize {
    float x;
    float y;
    float w;
    float h;

    PosSize(float x, float y, float w, float h) { this->x = x; this->y = y; this->w = w; this->h = h; }

    PosSize(Vector2 v1, Vector2 v2) { this->x = v1.x; this->y = v1.y; this->w = v2.x; this->h = v2.y; }

    PosSize(Vector2Int v1, Vector2Int v2) {
        this->x = (float)v1.x; this->y = (float)v1.y; this->w = (float)v2.x; this->h = (float)v2.y;
    }
};

// Pos Size Int
struct PosSizeInt {
    int x;
    int y;
    int w;
    int h;

    PosSizeInt(int x, int y, int w, int h) { this->x = x; this->y = y; this->w = w; this->h = h; }

    PosSizeInt(Vector2Int v1, Vector2Int v2) { this->x = v1.x; this->y = v1.y; this->w = v2.x; this->h = v2.y; }

    PosSizeInt(Vector2 v1, Vector2 v2) {
        this->x = (int)v1.x; this->y = (int)v1.y; this->w = (int)v2.x; this->h = (int)v2.y;
    }
};

struct BoundingBox {
    Vector2 start_pos;
    Vector2 end_pos;
};

#endif //TYPES_H
