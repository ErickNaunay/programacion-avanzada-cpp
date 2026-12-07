#pragma once

#include "vector2d.h"
using namespace std;

class Colisionable{
public:
    virtual Vector2D getPosicion() const = 0;

    virtual void recibirImpacto() = 0;

    virtual ~Colisionable() = default;
};