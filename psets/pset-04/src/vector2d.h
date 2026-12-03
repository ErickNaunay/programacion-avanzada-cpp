// src/vector2d.h
#pragma once

#include <ostream>

class Vector2D {
public:
    Vector2D() : x(0), y(0) {}
    Vector2D(int x_, int y_) : x(x_), y(y_) {}

    int getX() const { return x; }
    int getY() const { return y; }

    Vector2D operator+(const Vector2D& otro) const {
        return Vector2D(x + otro.x, y + otro.y);
    }

    bool operator==(const Vector2D& otro) const {
        return x == otro.x && y == otro.y;
    }

private:
    int x;
    int y;
};

inline std::ostream& operator<<(std::ostream& salida, const Vector2D& v) {
    salida << "(" << v.getX() << ", " << v.getY() << ")";
    return salida;
}