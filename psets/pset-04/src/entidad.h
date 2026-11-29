#pragma once

#include "vector2d.h"

class Dibujable {
public:
    virtual ~Dibujable() = default;
    virtual char simbolo() const = 0;
};

class Colisionable {
public:
    virtual ~Colisionable() = default;
    virtual Vector2D getPosicion() const = 0;
    virtual void recibirImpacto() = 0;
};

class Entidad : public Dibujable, public Colisionable {
public:
    Entidad(Vector2D posicionInicial, int vidasIniciales)
        : posicion(posicionInicial), vidas(vidasIniciales) {
    }

    virtual ~Entidad() = default;

    Vector2D getPosicion() const override {
        return posicion;
    }

    void recibirImpacto() override {
        if (vidas > 0) {
            vidas--;
        }
    }

    int getVidas() const {
        return vidas;
    }

    bool destruida() const {
        return vidas <= 0;
    }

    virtual void actualizar(int cuadro) = 0;

protected:
    Vector2D posicion;
    int vidas;
};