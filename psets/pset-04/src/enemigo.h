#pragma once

#include "entidad.h"

class Enemigo : public Entidad{
private:
    int direccion = 1;

protected:
    int getDireccion() const{
        return direccion;
    }

    void cambiarDireccion(){
        direccion = -direccion;
    }

public:
    Enemigo(Vector2D posicion, int vidas)
        : Entidad(posicion, vidas){}

    ~Enemigo() override = default;

    virtual void mover(int cuadro, int ancho) = 0;

    virtual bool debeDisparar(int cuadro) const = 0;

    virtual int getPuntos() const = 0;
};

class EnemigoRaso : public Enemigo {
private:
    int columnaInicial;

public:
    EnemigoRaso(Vector2D posicion)
        : Enemigo(posicion, 1),
          columnaInicial(posicion.getX()) {}

    char getSimbolo() const override{
        return 'W';
    }

    int getPuntos() const override{
        return 10;
    }

    void mover(int cuadro, int ancho) override{
        if (cuadro % 10 != 0) {
            return;
        }

        Vector2D siguiente =
            getPosicion() + Vector2D(getDireccion(), 0);

        if(siguiente.getX() < 0 ||
            siguiente.getX() >= ancho){

            cambiarDireccion();

            setPosicion(
                getPosicion() + Vector2D(0, 1));

        }
        else{
            setPosicion(siguiente);
        }
    }

    bool debeDisparar(int cuadro) const override{
        return (cuadro + columnaInicial) % 60 == 0;
    }
};

class EnemigoZigzag : public Enemigo {
private:
    int avances = 0;

public:
    EnemigoZigzag(Vector2D posicion)
        : Enemigo(posicion, 1) {}

    char getSimbolo() const override{
        return 'M';
    }

    int getPuntos() const override{
        return 20;
    }

    void mover(int cuadro, int ancho) override{
        if(cuadro % 5 != 0){
            return;
        }

        Vector2D siguiente =
            getPosicion() + Vector2D(getDireccion(), 0);

        // Si encuentra el borde
        if(siguiente.getX() < 0 || siguiente.getX() >= ancho){
            cambiarDireccion();
            avances = 0;
            return;
        }

        // Avance horizontal
        setPosicion(siguiente);
        avances++;

        // Despues de cuatro avances
        if(avances == 4){
            cambiarDireccion();

            setPosicion(getPosicion() + Vector2D(0, 1));

            avances = 0;
        }
    }

    bool debeDisparar(int) const override{
        return false;
    }
};

class Nodriza : public Enemigo{
public:
    Nodriza(Vector2D posicion)
        : Enemigo(posicion, 3) {}

    char getSimbolo() const override{
        if(getVidas() == 3){
            return 'N';
        }

        return 'n';
    }

    void dibujar(Grilla<char>& pantalla) const override{
        Entidad::dibujar(pantalla);
    }

    int getPuntos() const override{
        return 100;
    }

    void mover(int cuadro, int ancho) override {
        if (cuadro % 3 != 0) {
            return;
        }

        Vector2D siguiente =
            getPosicion() + Vector2D(getDireccion(), 0);

        if(siguiente.getX() < 0 || siguiente.getX() >= ancho){

            cambiarDireccion();

            siguiente = getPosicion() +
                        Vector2D(getDireccion(), 0);
        }

        if(siguiente.getX() >= 0 && siguiente.getX() < ancho){
            setPosicion(siguiente);
        }
    }

    bool debeDisparar(int cuadro) const override {
        return cuadro % 15 == 0;
    }
};

class EnemigoCentinela : public Enemigo {
public:
    // Constructor
    EnemigoCentinela(Vector2D posicion)
        : Enemigo(posicion, 2) {}

    // Simbolo
    char getSimbolo() const override {
        return 'C';
    }

    // Puntaje
    int getPuntos() const override {
        return 50;
    }

    // Movimiento vertical
    void mover(int cuadro, int) override {
        if (cuadro % 30 != 0) {
            return;
        }

        setPosicion(
            getPosicion() + Vector2D(0, 1));
    }

    // Disparo
    bool debeDisparar(int cuadro) const override {
        return cuadro % 25 == 0;
    }
};