#pragma once

#include <ostream>

class Vector2D {
public:
    int x;
    int y;

    Vector2D(int x0 = 0, int y0 = 0) {
        x = x0;
        y = y0;
    }

    Vector2D operator+(const Vector2D& otro) const {
        return Vector2D(x + otro.x, y + otro.y);
    }

    bool operator==(const Vector2D& otro) const {
        return x == otro.x && y == otro.y;//misma celda de nave 
    }

    friend std::ostream& operator<<(std::ostream& os, const Vector2D& v) {
        os << "(" << v.x << ", " << v.y << ")";
        return os;
    }
    //Porque a la izquierda del << está cout, no un Vector2D. 
    //La función no puede ser un método de Vector2D, así que va afuera.
    //devuelve os para poder encadenar: 
    //cout << a << b funciona porque cout << a devuelve cout, y a eso se le aplica << b.
};
