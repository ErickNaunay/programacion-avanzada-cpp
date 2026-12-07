#pragma once

#include "enemigo.h"

// Mi extension. La patrulla vigila un tramo de 8 columnas a la derecha de su
// columna inicial: va hasta el final del tramo, vuelve al inicio y, cada vez
// que completa la vuelta, baja una fila. Si el tramo choca con el borde del
// campo, se da vuelta antes. Aguanta 2 impactos, vale 40 puntos y dispara
// cada 25 cuadros.
class Patrulla : public Enemigo {
public:
    static constexpr int LARGO_TRAMO = 8;

    Patrulla(Vector2D posicion, int anchoCampo)
        : Enemigo(posicion, 2, 'P'),
          columnaInicial(posicion.getX()),
          ancho(anchoCampo),
          direccion(1),
          contador(0) {}

    // Cada 4 cuadros avanza una columna.
    void mover(int cuadroActual) override {
        (void)cuadroActual;
        contador++;
        if (contador < 4) {
            return;
        }
        contador = 0;

        Vector2D actual = getPosicion();
        int siguiente = actual.getX() + direccion;
        bool fueraDelTramo = siguiente > columnaInicial + LARGO_TRAMO || siguiente >= ancho;

        if (direccion == 1 && fueraDelTramo) {
            direccion = -1;
            siguiente = actual.getX() - 1;
        } else if (direccion == -1 && siguiente < columnaInicial) {
            // Termino la vuelta: baja una fila y empieza otra ida.
            direccion = 1;
            setPosicion(Vector2D(actual.getX(), actual.getY() + 1));
            return;
        }
        setPosicion(Vector2D(siguiente, actual.getY()));
    }

    bool disparaEnCuadro(int cuadroActual) const override {
        return cuadroActual % 25 == 0;
    }

    int getPuntos() const override {
        return 40;
    }

private:
    int columnaInicial;
    int ancho;
    int direccion;
    int contador;
};
