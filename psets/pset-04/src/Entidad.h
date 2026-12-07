// Interfaces y clases base de los objetos que se dibujan o reciben impactos.
#pragma once

#include "Arma.h"
#include "Grilla.h"
#include "Vector2D.h"

class Dibujable {
public:
    virtual void dibujar(Grilla<char>& pantalla) const = 0;
    virtual ~Dibujable() = default;
};

class Colisionable {
public:
    virtual Vector2D posicion() const = 0;
    virtual void recibirImpacto() = 0;
    virtual ~Colisionable() = default;
};

class Entidad : public Dibujable, public Colisionable {
protected:
    Vector2D lugar;

public:
    explicit Entidad(Vector2D posicionInicial) : lugar(posicionInicial) {}
    virtual ~Entidad() = default;

    Vector2D posicion() const override { return lugar; }
    virtual char simbolo() const = 0;
    virtual void mover(int cuadro, int columnaNave) = 0;

    void dibujar(Grilla<char>& pantalla) const override {
        if (lugar.getX() >= 0 && lugar.getX() < pantalla.getAncho() &&
            lugar.getY() >= 0 && lugar.getY() < pantalla.getAlto()) {
            pantalla.at(lugar.getX(), lugar.getY()) = simbolo();
        }
    }
};

class NaveJugador : public Entidad {
private:
    int vidas;
    Arma arma;

public:
    NaveJugador() : Entidad(Vector2D(30, 19)), vidas(3), arma(5) {}

    int getVidas() const { return vidas; }
    char simbolo() const override { return 'A'; }
    void mover(int, int) override {}

    void moverIzquierda() {
        if (lugar.getX() > 0) {
            lugar = lugar + Vector2D(-1, 0);
        }
    }

    void moverDerecha() {
        if (lugar.getX() < 59) {
            lugar = lugar + Vector2D(1, 0);
        }
    }

    bool puedeDisparar(int ultimoCuadroCompletado) {
        return arma.disparar(ultimoCuadroCompletado);
    }

    void recibirImpacto() override {
        if (vidas > 0) {
            --vidas;
        }
    }

    void destruir() { vidas = 0; }
};

class Proyectil : public Entidad {
private:
    bool jugador;
    bool activo;

public:
    Proyectil(Vector2D lugarInicial, bool delJugador)
        : Entidad(lugarInicial), jugador(delJugador), activo(true) {}

    bool esDelJugador() const { return jugador; }
    bool estaActivo() const { return activo; }
    char simbolo() const override { return jugador ? '|' : '!'; }

    void mover(int, int) override {
        if (jugador) {
            lugar = lugar + Vector2D(0, -1);
        } else {
            lugar = lugar + Vector2D(0, 1);
        }
    }

    void recibirImpacto() override { activo = false; }
};
