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
