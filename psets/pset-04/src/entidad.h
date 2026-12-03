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

    Vector2D getPosicion() const override {
        return posicion;
    }

    void recibirImpacto() override {
        if (vidas > 0) {
            vidas--;
        }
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
