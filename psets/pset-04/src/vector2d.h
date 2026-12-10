
#pragma once
#include <iostream>

class Vector2D {
private:
    int x;
    int y;

public:
    Vector2D(int x = 0, int y = 0)
        : x(x), y(y) {
    }

    int getX() const {
        return x;
    }

    int getY() const {
        return y;
    }

    Vector2D operator+(const Vector2D& otro) const {
        return Vector2D(x + otro.x, y + otro.y);
    }

    bool operator==(const Vector2D& otro) const {
        return x == otro.x && y == otro.y;
    }

    friend std::ostream& operator<<(std::ostream& salida,
                                    const Vector2D& vector) {
        salida << "(" << vector.x << ", " << vector.y << ")";
        return salida;
    }
};
