#pragma once

#include "arma.h"
#include "entidad.h"

class NaveJugador : public Entidad {
public:
    NaveJugador()
        : Entidad(Vector2D(30, 19)), vidas(3), arma(5) {}

    void moverIzquierda() {
        if (posicion.getX() > 0) {
            posicion = Vector2D(posicion.getX() - 1, 19);
        }
    }

    void moverDerecha() {
        if (posicion.getX() < 59) {
            posicion = Vector2D(posicion.getX() + 1, 19);
        }
    }

    char simbolo() const override {
        return 'A';
    }

    void recibirImpacto() override {
        if (vidas > 0) {
            vidas--;
        }
        if (vidas <= 0) {
            destruida = true;
        }
    }

    void destruir() {
        vidas = 0;
        destruida = true;
    }

    int getVidas() const {
        return vidas;
    }

    bool puedeDisparar(int cuadro) const {
        return arma.puedeDisparar(cuadro);
    }

    void registrarDisparo(int cuadro) {
        arma.registrarDisparo(cuadro);
    }

    void reiniciar() {
        posicion = Vector2D(30, 19);
        vidas = 3;
        destruida = false;
        arma = Arma(5);
    }

private:
    int vidas;
    Arma arma;
};
