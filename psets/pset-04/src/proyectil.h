#pragma once

#include "entidad.h"

enum class TipoProyectil {
    Jugador,
    Enemigo
};

class Proyectil : public Entidad {
public:
    Proyectil(Vector2D nuevaPosicion, TipoProyectil nuevoTipo)
        : Entidad(nuevaPosicion), tipo(nuevoTipo) {}

    void mover() {
        int deltaY = tipo == TipoProyectil::Jugador ? -1 : 1;
        posicion = Vector2D(posicion.getX(), posicion.getY() + deltaY);
    }

    char simbolo() const override {
        return tipo == TipoProyectil::Jugador ? '|' : '!';
    }

    void recibirImpacto() override {
        destruida = true;
    }

    void destruir() {
        destruida = true;
    }

    TipoProyectil getTipo() const {
        return tipo;
    }

private:
    TipoProyectil tipo;
};
