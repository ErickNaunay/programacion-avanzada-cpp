#pragma once

#include "entidad.h"

class Proyectil : public Entidad {
public:
    // El de la nave se dibuja '|' y sube; el enemigo se dibuja '!' y baja.
    Proyectil(Vector2D posicion, bool deLaNave)
        : Entidad(posicion, 1, deLaNave ? '|' : '!'),
          velocidad(deLaNave ? Vector2D(0, -1) : Vector2D(0, 1)),
          esDeNave(deLaNave) {}

    void mover(int cuadroActual) override {
        (void)cuadroActual;
        setPosicion(getPosicion() + velocidad);
    }

    bool esDeLaNave() const {
        return esDeNave;
    }

private:
    Vector2D velocidad;
    bool esDeNave;
};
