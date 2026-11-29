#pragma once

#include <ostream>

class Vector2D {
public:
    Vector2D(int xInicial = 0, int yInicial = 0)
        : x(xInicial), y(yInicial) {
    }

    Vector2D operator+(const Vector2D& otro) const {
        return Vector2D(x + otro.x, y + otro.y);
    }

    bool operator==(const Vector2D& otro) const {
        return x == otro.x && y == otro.y;
    }

    friend std::ostream& operator<<(std::ostream& salida, const Vector2D& vector) {
        salida << "(" << vector.x << ", " << vector.y << ")";
        return salida;
    }

    int getX() const {
        return x;
    }

    int getY() const {
        return y;
    }

private:
    int x;
    int y;
};