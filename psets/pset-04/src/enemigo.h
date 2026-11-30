#pragma once

#include "constantes.h"
#include "entidad.h"

class Enemigo : public Entidad {
public:
    Enemigo(Vector2D posicionInicial, int vidasIniciales)
        : Entidad(posicionInicial, vidasIniciales) {
    }


    //funciones virtuales puras que se pueden heredar
    virtual void mover(int cuadro) = 0;
    virtual bool debeDisparar(int cuadro) const = 0;// decide cuanto se mueve segun el rango
    virtual int puntos() const = 0;

protected:// la pueden usar las hijaas pero no todo el mndo 
    static bool columnaDentro(int x) {
        return x >= 0 && x < ANCHO_CAMPO;
        //si la columna x está dentro del campo (entre 0 y 59). 
        //está en la base para no escribirla 4 veces.
    }
};
