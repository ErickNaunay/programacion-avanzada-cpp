
#pragma once
#include "entidad.h"

enum class TipoProyectil {
    Jugador,
    Enemigo
};

class Proyectil : public Entidad {
private:
    TipoProyectil tipo;

public:
    Proyectil(Vector2D posicion, TipoProyectil tipo)
        : Entidad(posicion), tipo(tipo) {
    }

    void actualizar() override {
        if (tipo == TipoProyectil::Jugador) {
            posicion = posicion + Vector2D(0, -1);
        } else {
            posicion = posicion + Vector2D(0, 1);
        }
    }

    void dibujar(Grilla<char>& pantalla) const override {
        pantalla.at(posicion.getX(), posicion.getY()) =
            (tipo == TipoProyectil::Jugador) ? '|' : '!';
    }

    void recibirImpacto(int) override {
    }

    bool esDelJugador() const {
        return tipo == TipoProyectil::Jugador;
    }

    bool estaFueraDelCampo() const {
        return posicion.getY() < 0 || posicion.getY() >= 20;
    }

    ~Proyectil() override = default;
};
