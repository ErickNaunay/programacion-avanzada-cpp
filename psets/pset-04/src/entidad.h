#pragma once

#include <stdexcept>
#include "interfaces.h"
#include "vector2d.h"
#include "grilla.h"

class Entidad : public Dibujable, public Colisionable {
public:
    Entidad(Vector2D posicion, int vidas, char caracter) {
        if (vidas <= 0) {
            throw std::invalid_argument("vidas no positivas");
        }
        this->posicion = posicion;
        this->vidas = vidas;
        this->caracter = caracter;
    }

    virtual ~Entidad() {}

    // Cada derivada decide como se mueve en un cuadro. Al ser virtual pura,
    // Entidad es abstracta: no se puede crear un objeto Entidad directamente.
    virtual void mover(int cuadroActual) = 0;

    Vector2D getPosicion() const override {
        return posicion;
    }

    void recibirImpacto() override {
        if (vidas > 0) {
            vidas--;
        }
    }

    // Deja la entidad sin vidas (un proyectil que choca, la nave alcanzada
    // por un enemigo en la fila 19).
    void destruir() {
        vidas = 0;
    }

    bool estaDestruida() const {
        return vidas <= 0;
    }

    int getVidas() const {
        return vidas;
    }

    char getCaracter() const {
        return caracter;
    }

    void dibujar(Grilla<char>& pantalla) const override {
        pantalla.at(posicion.getX(), posicion.getY()) = caracter;
    }

protected:
    void setPosicion(Vector2D nueva) {
        posicion = nueva;
    }

    void setCaracter(char nuevo) {
        caracter = nuevo;
    }

private:
    Vector2D posicion;
    int vidas;
    char caracter;
};
