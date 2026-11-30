#pragma once

#include "interfaces.h"

class Entidad : public Dibujable, public Colisionable {
public:
    Entidad(Vector2D posicionInicial, int vidasIniciales) {//Toda entidad nace con una 
                                                            //posición y un número de vidas.
        posicion = posicionInicial;
        vidas = vidasIniciales;
    }

    virtual char simbolo() const = 0;
//Cada hija dice con qué letra se dibuja ('A', 'W', '|'...).



//override reemplaza al padre
    void dibujar(Grilla<char>& pantalla) const override {//escribe su símbolo en su celda, 
                                                        //si está dentro del campo.
        if (pantalla.contiene(posicion.x, posicion.y)) {
            pantalla.at(posicion.x, posicion.y) = simbolo();
        }
    }

    Vector2D getPosicion() const override {
        return posicion;
    }

    void recibirImpacto() override { // impacto de proyectil
        if (vidas > 0) {
            vidas--;
        }
    }

    
    //funciones de ayuda 
    int getVidas() const {
        return vidas;
    }

    bool estaDestruida() const {
        return vidas <= 0;
    }
// cuando llega a fila 19 se destruye
    void destruir() {
        vidas = 0;
    }

protected:
    Vector2D posicion;
    int vidas;
};
