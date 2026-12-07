#pragma once

#include "entidad.h"

class Proyectil : public Entidad {
private:
    bool delJugador;

public:
    Proyectil(Vector2D posicion, bool delJugador)
        : Entidad(posicion, 1),
          delJugador(delJugador) {}

    bool esDelJugador() const {
        return delJugador;
    }

    char getSimbolo() const override {
        if (delJugador) {
            return '|';
        }

        return '!';
    }

    void mover() {
        if (estaDestruida()) {
            return;
        }

        if (delJugador) {
            setPosicion(
                getPosicion() + Vector2D(0, -1));
        } else {
            setPosicion(
                getPosicion() + Vector2D(0, 1));
        }
    }

    bool fueraDelCampo(int ancho, int alto) const {
        Vector2D posicion = getPosicion();

        return posicion.getX() < 0 ||
               posicion.getX() >= ancho ||
               posicion.getY() < 0 ||
               posicion.getY() >= alto;
    }
};