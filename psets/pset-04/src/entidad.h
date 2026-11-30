#pragma once

#include "grilla.h"
#include "vector2d.h"

class Dibujable {
public:
    virtual ~Dibujable() = default;
    virtual void dibujar(Grilla<char>& pantalla) const = 0;
};

class Colisionable {
public:
    virtual ~Colisionable() = default;
    virtual Vector2D posicion() const = 0;
    virtual void recibirImpacto() = 0;
};

class Entidad : public Dibujable, public Colisionable {
protected:
    Vector2D pos_;
    int vidas_;

public:
    Entidad(Vector2D pos, int vidas) : pos_(pos), vidas_(vidas) {}
    virtual ~Entidad() = default;

    Vector2D posicion() const override {
        return pos_;
    }

    void recibirImpacto() override {
        if (vidas_ > 0) {
            vidas_--;
        }
    }

    bool estaViva() const {
        return vidas_ > 0;
    }

    int vidas() const {
        return vidas_;
    }

    virtual void actualizar(int cuadro) = 0;
};