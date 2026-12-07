#pragma once

#include "enemigo.h"

class Nodriza : public Enemigo {
public:
    Nodriza(Vector2D posicion, int anchoCampo)
        : Enemigo(posicion, 3, 'N'),
          ancho(anchoCampo),
          direccion(1),
          contador(0) {}

    // Cada 3 cuadros avanza una columna. En el borde rebota: cambia de
    // direccion y avanza hacia el otro lado en el mismo paso. Nunca baja.
    void mover(int cuadroActual) override {
        (void)cuadroActual;
        contador++;
        if (contador < 3) {
            return;
        }
        contador = 0;

        Vector2D actual = getPosicion();
        if (actual.getX() + direccion < 0 || actual.getX() + direccion >= ancho) {
            direccion = -direccion;
        }
        setPosicion(actual + Vector2D(direccion, 0));
    }

    bool disparaEnCuadro(int cuadroActual) const override {
        return cuadroActual % 15 == 0;
    }

    int getPuntos() const override {
        return 100;
    }

    // Con sus 3 vidas se dibuja 'N'; despues del primer impacto, 'n'.
    void dibujar(Grilla<char>& pantalla) const override {
        Vector2D p = getPosicion();
        pantalla.at(p.getX(), p.getY()) = (getVidas() == 3) ? 'N' : 'n';
    }

private:
    int ancho;
    int direccion;
    int contador;
};
