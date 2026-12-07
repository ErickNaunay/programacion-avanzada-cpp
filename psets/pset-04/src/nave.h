
#pragma once
#include <stdexcept>
#include "entidad.h"

class Arma {
private:
    int cadencia;
    int ultimoDisparo;

public:
    explicit Arma(int cadencia = 5)
        : cadencia(cadencia), ultimoDisparo(-1000000) {
        if (cadencia < 1) {
            throw std::invalid_argument("Cadencia invalida");
        }
    }

    bool puedeDisparar(int cuadro) const {
        return cuadro - ultimoDisparo >= cadencia;
    }

    bool disparar(int cuadro) {
        if (!puedeDisparar(cuadro)) {
            return false;
        }

        ultimoDisparo = cuadro;
        return true;
    }

    void setCadencia(int nuevaCadencia) {
        if (nuevaCadencia < 1) {
            throw std::invalid_argument("Cadencia invalida");
        }

        cadencia = nuevaCadencia;
    }

    int getCadencia() const {
        return cadencia;
    }
};

class NaveJugador : public Entidad {
private:
    int vidas;
    Arma arma;

public:
    NaveJugador()
        : Entidad(Vector2D(30, 19)),
          vidas(3),
          arma(5) {
    }

    void moverIzquierda() {
        if (posicion.getX() > 0) {
            posicion = posicion + Vector2D(-1, 0);
        }
    }

    void moverDerecha() {
        if (posicion.getX() < 59) {
            posicion = posicion + Vector2D(1, 0);
        }
    }

    void recibirImpacto(int dano) override {
        if (dano > 0) {
            vidas -= dano;

            if (vidas < 0) {
                vidas = 0;
            }
        }
    }

    bool estaDestruida() const {
        return vidas == 0;
    }

    int getVidas() const {
        return vidas;
    }

    bool disparar(int cuadro) {
        return arma.disparar(cuadro);
    }

    void actualizar() override {
    }

    void dibujar(Grilla<char>& pantalla) const override {
        pantalla.at(posicion.getX(), posicion.getY()) = 'A';
    }

    ~NaveJugador() override = default;
};
