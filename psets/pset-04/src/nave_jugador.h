#pragma once

#include "arma.h"
#include "constantes.h"
#include "entidad.h"

class NaveJugador : public Entidad {
public:
    NaveJugador() : Entidad(Vector2D(30, FILA_NAVE), 3, 'A'), arma(5) {}

    // La nave no se mueve sola: solo con las teclas.
    void mover(int cuadroActual) override {
        (void)cuadroActual;
    }

    void moverIzquierda() {
        Vector2D p = getPosicion();
        if (p.getX() > 0) {
            setPosicion(p + Vector2D(-1, 0));
        }
    }

    void moverDerecha() {
        Vector2D p = getPosicion();
        if (p.getX() < ANCHO_CAMPO - 1) {
            setPosicion(p + Vector2D(1, 0));
        }
    }

    // La nave delega la cadencia en su arma (composicion).
    bool intentarDisparar(int cuadro) {
        return arma.disparar(cuadro);
    }

private:
    Arma arma;
};
