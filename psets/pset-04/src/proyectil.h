#pragma once

#include "entidad.h"

class Proyectil : public Entidad {
public:
    Proyectil(Vector2D posicionInicial, bool esDeLaNaveInicial) : Entidad(posicionInicial, 1) {
        deLaNave = esDeLaNaveInicial;
    //Nace con 1 vida: con un solo golpe
    }

    void mover() {
        if (deLaNave) {   
            posicion.y--;  // de la nave: SUBE
        } else {
            posicion.y++; //es de un enemigo baja
        }
    }

    bool esDeLaNave() const {
        return deLaNave;  //true disparo la nave y false un enemigo
    }

    char simbolo() const override {
        return deLaNave ? '|' : '!';
    }

private:
    bool deLaNave;
};
