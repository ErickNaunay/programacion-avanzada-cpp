#pragma once

#include "vector2d.h"
#include "grilla.h"

class Dibujable {
public:
    virtual ~Dibujable() {}
    virtual void dibujar(Grilla<char>& pantalla) const = 0;
};

class Colisionable {
public:
    virtual ~Colisionable() {}
    virtual Vector2D getPosicion() const = 0;
    virtual void recibirImpacto() = 0;
};
