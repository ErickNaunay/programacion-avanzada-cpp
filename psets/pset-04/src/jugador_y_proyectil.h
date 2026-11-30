#pragma once

#include "arma.h"
#include "entidad.h"

class Proyectil : public Entidad {
private:
    bool deJugador_;

public:
    Proyectil(Vector2D pos, bool deJugador)
        : Entidad(pos, 1), deJugador_(deJugador) {}

    bool esDeJugador() const {
        return deJugador_;
    }

    void dibujar(Grilla<char>& pantalla) const override {
        if (estaViva() && pos_.x >= 0 && pos_.x < 60 && pos_.y >= 0 && pos_.y < 20) {
            pantalla.at(pos_.x, pos_.y) = deJugador_ ? '|' : '!';
        }
    }

    void actualizar(int /*cuadro*/) override {
        if (!estaViva()) {
            return;
        }
        pos_.y += deJugador_ ? -1 : 1;
        if (pos_.y < 0 || pos_.y >= 20) {
            vidas_ = 0;
        }
    }
};

class NaveJugador : public Entidad {
private:
    Arma arma_;

public:
    explicit NaveJugador(int cadenciaArma = 5)
        : Entidad(Vector2D(30, 19), 3), arma_(cadenciaArma) {}

    void dibujar(Grilla<char>& pantalla) const override {
        if (estaViva()) {
            pantalla.at(pos_.x, pos_.y) = 'A';
        }
    }

    void actualizar(int /*cuadro*/) override {}

    void moverIzquierda() {
        if (pos_.x > 0) {
            pos_.x--;
        }
    }

    void moverDerecha() {
        if (pos_.x < 59) {
            pos_.x++;
        }
    }

    bool intentarDisparar(int cuadro) {
        return arma_.intentarDisparar(cuadro);
    }

    void reiniciarPosicionYVidas() {
        pos_ = Vector2D(30, 19);
        vidas_ = 3;
        arma_.reiniciar();
    }

    void reiniciarArmaParaOleada() {
        arma_.reiniciar();
    }

    Arma& arma() { return arma_; }
    const Arma& arma() const { return arma_; }
};