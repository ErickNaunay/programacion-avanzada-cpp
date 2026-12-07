#pragma once

#include "entidad.h"
#include "arma.h"
#include "proyectil.h"

#include <optional>

class NaveJugador : public Entidad {
private:
    Arma arma;

public:
    NaveJugador()
        : Entidad(Vector2D(30, 19), 3),
          arma(5) {}

    char getSimbolo() const override {
        return 'A';
    }

    void moverIzquierda() {
        if (estaDestruida()) {
            return;
        }

        if (getPosicion().getX() > 0) {
            setPosicion(
                getPosicion() + Vector2D(-1, 0));
        }
    }

    void moverDerecha() {
        if (estaDestruida()) {
            return;
        }

        if (getPosicion().getX() < 59) {
            setPosicion(
                getPosicion() + Vector2D(1, 0));
        }
    }

    std::optional<Proyectil> disparar(int cuadro) {
        if (estaDestruida()) {
            return std::nullopt;
        }

        if (!arma.disparar(cuadro)) {
            return std::nullopt;
        }

        Vector2D posicionProyectil =
            getPosicion() + Vector2D(0, -1);

        return Proyectil(posicionProyectil, true);
    }

    const Arma& getArma() const {
        return arma;
    }
};