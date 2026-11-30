#pragma once

#include <memory>
#include <stdexcept>

#include "bombardero.h"
#include "enemigos.h"

inline bool esCaracterDeEnemigo(char c) { // la letra es un enemigo?
    return c == 'W' || c == 'M' || c == 'N' || c == 'B';
}

inline std::unique_ptr<Enemigo> crearEnemigo(char c, Vector2D posicion) {// dame un enemigo en esa posicion 
    switch (c) {
        case 'W':
            return std::make_unique<EnemigoRaso>(posicion);
        case 'M':
            return std::make_unique<EnemigoZigzag>(posicion);
        case 'N':
            return std::make_unique<Nodriza>(posicion);
        case 'B':
            return std::make_unique<Bombardero>(posicion);
    }
    throw std::invalid_argument("caracter desconocido en el nivel");
}
