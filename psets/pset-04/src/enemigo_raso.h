#pragma once

#include "enemigo.h"

class EnemigoRaso : public Enemigo {
public:
    EnemigoRaso(Vector2D posicion, int anchoCampo)
        : Enemigo(posicion, 1, 'W'),
          columnaInicial(posicion.getX()),
          ancho(anchoCampo),
          direccion(1),
          contador(0) {}

    void mover(int cuadroActual) override {
        (void)cuadroActual;
        contador++;
        if (contador < 10) {
            return;
        }
        contador = 0;

        Vector2D actual = getPosicion();
        int nuevaColumna = actual.getX() + direccion;
        if (nuevaColumna < 0 || nuevaColumna >= ancho) {
            direccion = -direccion;
            setPosicion(Vector2D(actual.getX(), actual.getY() + 1));
        } else {
            setPosicion(Vector2D(nuevaColumna, actual.getY()));
        }
    }

    bool disparaEnCuadro(int cuadroActual) const override {
        return (cuadroActual + columnaInicial) % 60 == 0;
    }

    int getPuntos() const override {
        return 10;
    }

private:
    int columnaInicial;
    int ancho;
    int direccion;
    int contador;
};
