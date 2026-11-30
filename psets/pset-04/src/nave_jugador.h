#pragma once

#include <optional>

#include "arma.h"
#include "constantes.h"
#include "entidad.h"

class NaveJugador : public Entidad {
public:
    NaveJugador()
        : Entidad(Vector2D(COLUMNA_INICIAL_NAVE, FILA_NAVE), VIDAS_INICIALES_NAVE),//posicion vidas y cadencia
          arma(CADENCIA_ARMA) {
    }

    void moverIzquierda() { //aa
        if (posicion.x > 0) {
            posicion.x--;
        }
    }

    void moverDerecha() {//dd
        if (posicion.x < ANCHO_CAMPO - 1) {
            posicion.x++;
        }
    }

    std::optional<Vector2D> disparar(int cuadro) {
        if (!arma.disparar(cuadro)) { //pregunta a arma si puede disparar
            return std::nullopt;
        }
        return posicion + Vector2D(0, -1); //donde nace la bala una arriba del jugador
    }

        void reiniciar() {
        posicion = Vector2D(COLUMNA_INICIAL_NAVE, FILA_NAVE);   // vuelve a (30, 19)
        vidas = VIDAS_INICIALES_NAVE;                           // vuelve a 3 vidas
        arma.reiniciar();                                       // el arma olvida el último disparo
    }

    Arma& getArma() {
        return arma;
    }

    char simbolo() const override {
        return 'A';
    }

private:
    Arma arma;
};
