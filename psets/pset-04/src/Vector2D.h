// Guarda coordenadas (columna, fila) y permite sumar y comparar posiciones.
#pragma once

#include <ostream>

class Vector2D {
private:
    int x;
    int y;

public:
    Vector2D(int x = 0, int y = 0) : x(x), y(y) {}

    int getX() const { return x; }
    int getY() const { return y; }

    Vector2D operator+(const Vector2D& otro) const {
        return Vector2D(x + otro.x, y + otro.y);
    }

    bool operator==(const Vector2D& otro) const {
        return x == otro.x && y == otro.y;
    }
};

inline std::ostream& operator<<(std::ostream& salida, const Vector2D& v) {
    salida << "(" << v.getX() << ", " << v.getY() << ")";
    return salida;
}
