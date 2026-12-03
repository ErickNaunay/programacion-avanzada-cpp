#pragma once

#include "enemigo.h"

class EnemigoZigzag : public Enemigo {
public:
    EnemigoZigzag(Vector2D posicion, int anchoCampo)
        : Enemigo(posicion, 1, 'M'),
          ancho(anchoCampo),
          direccion(1),
          contadorCuadros(0),
          avancesSeguidos(0) {}

    void mover(int cuadroActual) override {
        (void)cuadroActual;
        contadorCuadros++;
        if (contadorCuadros < 5) {
            return;
        }
        contadorCuadros = 0;

        Vector2D actual = getPosicion();
        int nuevaColumna = actual.getX() + direccion;
        if (nuevaColumna < 0 || nuevaColumna >= ancho) {
            direccion = -direccion;
            avancesSeguidos = 0;
            return;
        }

        setPosicion(Vector2D(nuevaColumna, actual.getY()));
        avancesSeguidos++;
        if (avancesSeguidos == 4) {
            direccion = -direccion;
            setPosicion(Vector2D(nuevaColumna, actual.getY() + 1));
            avancesSeguidos = 0;
        }
    }

    bool disparaEnCuadro(int cuadroActual) const override {
        (void)cuadroActual;
        return false;
    }

    int getPuntos() const override {
        return 20;
    }

private:
    int ancho;
    int direccion;
    int contadorCuadros;
    int avancesSeguidos;
};
