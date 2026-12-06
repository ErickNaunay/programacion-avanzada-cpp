#pragma once

#include <ostream>

class Vector2D {
private:
    int x;
    int y;
public:
    Vector2D() {
        x = 0;
        y = 0;
    }

    Vector2D(int nuevoX, int nuevoY) {
        x = nuevoX;
        y = nuevoY;
    }

    int getX() const {
        return x;
    }

    int getY() const {
        return y;
    }

    Vector2D operator+(Vector2D otro) const {
        return Vector2D(x + otro.x, y + otro.y);
    }

    bool operator==(Vector2D otro) const {
        return x == otro.x && y == otro.y;
    }
};

inline std::ostream& operator<<(std::ostream& salida, Vector2D vector) {
    salida << "(" << vector.getX() << ", " << vector.getY() << ")";
    return salida;
}
