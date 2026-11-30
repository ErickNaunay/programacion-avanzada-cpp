#pragma once

#include <ostream>

struct Vector2D {
    int x = 0;
    int y = 0;

    Vector2D() = default;
    Vector2D(int x_, int y_) : x(x_), y(y_) {}

    Vector2D operator+(const Vector2D& otro) const {
        return Vector2D(x + otro.x, y + otro.y);
    }

    bool operator==(const Vector2D& otro) const {
        return x == otro.x && y == otro.y;
    }
};

inline std::ostream& operator<<(std::ostream& os, const Vector2D& v) {
    os << "(" << v.x << ", " << v.y << ")";
    return os;
}