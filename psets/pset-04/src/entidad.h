#pragma once

#include "interfaces.h"

class Entidad : public Dibujable, public Colisionable {
public:
    explicit Entidad(Vector2D nuevaPosicion)
        : posicion(nuevaPosicion), destruida(false) {}

    virtual ~Entidad() = default;

    Vector2D getPosicion() const override {
        return posicion;
    }

    bool estaDestruida() const {
        return destruida;
    }

protected:
    Vector2D posicion;
    bool destruida;
};
