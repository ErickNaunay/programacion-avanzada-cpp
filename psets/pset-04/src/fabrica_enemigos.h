#pragma once

#include <memory>
#include <stdexcept>

#include "constantes.h"
#include "enemigo_raso.h"
#include "enemigo_zigzag.h"
#include "nodriza.h"
#include "patrulla.h"

// El unico lugar donde un caracter del nivel se convierte en un enemigo.
// Para agregar un enemigo nuevo se cambian estas dos funciones y se escribe
// su clase; Nivel y Juego no se tocan.

inline bool esCaracterDeEnemigo(char c) {
    return c == 'W' || c == 'M' || c == 'N' || c == 'P';
}

inline std::unique_ptr<Enemigo> crearEnemigo(char c, Vector2D posicion) {
    switch (c) {
        case 'W': return std::make_unique<EnemigoRaso>(posicion, ANCHO_CAMPO);
        case 'M': return std::make_unique<EnemigoZigzag>(posicion, ANCHO_CAMPO);
        case 'N': return std::make_unique<Nodriza>(posicion, ANCHO_CAMPO);
        case 'P': return std::make_unique<Patrulla>(posicion, ANCHO_CAMPO);
    }
    throw std::invalid_argument("caracter desconocido en el nivel");
}
