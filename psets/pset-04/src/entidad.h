#pragma once

#include "dibujable.h"
#include "colisionable.h"
#include <stdexcept>
using namespace std;

class Entidad : public Dibujable, public Colisionable{
private:
    Vector2D posicion;
    int vidas;

protected:
    void setPosicion(const Vector2D& nuevaPosicion){
        posicion = nuevaPosicion;
    }

public:
    Entidad(Vector2D posicion, int vidas)
        : posicion(posicion), vidas(vidas){

        if (vidas <= 0) {
            throw invalid_argument(
                "vidas no positivas");
        }
    }

    ~Entidad() override = default;

    Vector2D getPosicion() const override{
        return posicion;
    }

    int getVidas() const{
        return vidas;
    }

    void recibirImpacto() override{
        if(vidas > 0){
            vidas--;
        }
    }

    bool estaDestruida() const{
        return vidas == 0;
    }

    virtual char getSimbolo() const = 0;

    void dibujar(Grilla<char>& pantalla) const override{
        int x = posicion.getX();
        int y = posicion.getY();
        
        if (!estaDestruida() &&
            x >= 0 && x < pantalla.getAncho() &&
            y >= 0 && y < pantalla.getAlto()) {

            pantalla.at(x, y) = getSimbolo();
        }        
    }
};