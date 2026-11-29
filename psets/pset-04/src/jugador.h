#pragma once

#include <stdexcept>

#include "entidad.h"

class Arma {
public:
    Arma(int cadenciaInicial = 5)
        : cadencia(cadenciaInicial), ultimoDisparo(-1000000) {
        if (cadencia < 1) {
            throw std::invalid_argument("cadencia invalida");
        }
    }

    bool disparar(int cuadro) {
        if (cuadro - ultimoDisparo < cadencia) {
            return false;
        }

        ultimoDisparo = cuadro;
        return true;
    }

    void cambiarCadencia(int nuevaCadencia) {
        if (nuevaCadencia < 1) {
            throw std::invalid_argument("cadencia invalida");
        }

        cadencia = nuevaCadencia;
    }

    int getCadencia() const {
        return cadencia;
    }

private:
    int cadencia;
    int ultimoDisparo;
};

class NaveJugador : public Entidad {
public:
    NaveJugador()
        : Entidad(Vector2D(30, 19), 3), arma(5) {
    }

    char simbolo() const override {
        return 'A';
    }

    void actualizar(int) override {
    }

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

    bool disparar(int cuadro) {
        return arma.disparar(cuadro);
    }

    Arma& getArma() {
        return arma;
    }

private:
    Arma arma;
};

class Proyectil : public Entidad {
public:
    Proyectil(Vector2D posicionInicial, bool jugador)
        : Entidad(posicionInicial, 1), delJugador(jugador) {
    }

    char simbolo() const override {
        return delJugador ? '|' : '!';
    }

    void actualizar(int) override {
        if (delJugador) {
            posicion = Vector2D(posicion.getX(), posicion.getY() - 1);
        } else {
            posicion = Vector2D(posicion.getX(), posicion.getY() + 1);
        }
    }

private:
    bool delJugador;
};