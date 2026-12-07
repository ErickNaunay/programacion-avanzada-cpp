
#pragma once
#include "vector2d.h"
#include "grilla.h"

class Dibujable {
public:
    virtual void dibujar(Grilla<char>& pantalla) const = 0;

    virtual ~Dibujable() = default;
};

class Colisionable {
public:
    virtual Vector2D getPosicion() const = 0;

    virtual void recibirImpacto(int dano) = 0;

    virtual ~Colisionable() = default;
};

class Entidad : public Dibujable, public Colisionable {
protected:
    Vector2D posicion;

public:
    explicit Entidad(Vector2D posicion)
        : posicion(posicion) {
    }

    Vector2D getPosicion() const override {
        return posicion;
    }

    void setPosicion(Vector2D nuevaPosicion) {
        posicion = nuevaPosicion;
    }

    virtual void actualizar() = 0;

    virtual ~Entidad() = default;
};
