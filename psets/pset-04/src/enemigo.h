// src/enemigo.h
#pragma once

#include "entidad.h"

class Enemigo : public Entidad {
public:
    Enemigo(Vector2D posicion, int vidas, char caracter) : Entidad(posicion, vidas, caracter) {}

    virtual ~Enemigo() {}

    void mover(int cuadroActual) override = 0;
    virtual bool disparaEnCuadro(int cuadroActual) const = 0;
    virtual int getPuntos() const = 0;
};