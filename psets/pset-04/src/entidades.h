#pragma once

#include <stdexcept>

#include "vector2d.h"

const int ANCHO_CAMPO = 60;
const int FILA_NAVE = 19;

class Dibujable {
public:
    virtual ~Dibujable() {}
    virtual char caracter() = 0;
};

class Colisionable {
public:
    virtual ~Colisionable() {}
    virtual Vector2D posicion() = 0;
    virtual void recibirImpacto() = 0;
    virtual bool destruida() = 0;
};

class Entidad : public Dibujable, public Colisionable {
private:
    Vector2D posicionActual;
    int vidas;
public:
    Entidad(Vector2D posicionInicial, int vidasIniciales) {
        posicionActual = posicionInicial;
        vidas = vidasIniciales;
    }

    Vector2D posicion() override {
        return posicionActual;
    }

    void recibirImpacto() override {
        if (vidas > 0) {
            vidas = vidas - 1;
        }
    }

    bool destruida() override {
        return vidas <= 0;
    }

    int vidasRestantes() {
        return vidas;
    }

    void moverA(Vector2D nuevaPosicion) {
        posicionActual = nuevaPosicion;
    }

    virtual void avanzar(int cuadro) = 0;
};

class Enemigo : public Entidad {
private:
    int direccion;
public:
    Enemigo(Vector2D posicionInicial, int vidasIniciales) : Entidad(posicionInicial, vidasIniciales) {
        direccion = 1;
    }

    int getDireccion() {
        return direccion;
    }

    void cambiarDireccion() {
        direccion = -direccion;
    }

    virtual bool disparaEn(int cuadro) = 0;
    virtual int puntos() = 0;
};

class EnemigoRaso : public Enemigo {
private:
    int columnaInicial;
public:
    EnemigoRaso(Vector2D posicionInicial) : Enemigo(posicionInicial, 1) {
        columnaInicial = posicionInicial.getX();
    }

    char caracter() override {
        return 'W';
    }

    void avanzar(int cuadro) override {
        if (cuadro % 10 != 0) {
            return;
        }
        Vector2D actual = posicion();
        int siguienteX = actual.getX() + getDireccion();
        if (siguienteX < 0 || siguienteX >= ANCHO_CAMPO) {
            moverA(Vector2D(actual.getX(), actual.getY() + 1));
            cambiarDireccion();
        } else {
            moverA(Vector2D(siguienteX, actual.getY()));
        }
    }

    bool disparaEn(int cuadro) override {
        return (cuadro + columnaInicial) % 60 == 0;
    }

    int puntos() override {
        return 10;
    }
};

class EnemigoZigzag : public Enemigo {
private:
    int avancesSeguidos;
public:
    EnemigoZigzag(Vector2D posicionInicial) : Enemigo(posicionInicial, 1) {
        avancesSeguidos = 0;
    }

    char caracter() override {
        return 'M';
    }

    void avanzar(int cuadro) override {
        if (cuadro % 5 != 0) {
            return;
        }
        Vector2D actual = posicion();
        int siguienteX = actual.getX() + getDireccion();
        if (siguienteX < 0 || siguienteX >= ANCHO_CAMPO) {
            cambiarDireccion();
            avancesSeguidos = 0;
            return;
        }
        moverA(Vector2D(siguienteX, actual.getY()));
        avancesSeguidos = avancesSeguidos + 1;
        if (avancesSeguidos == 4) {
            Vector2D nueva = posicion();
            moverA(Vector2D(nueva.getX(), nueva.getY() + 1));
            cambiarDireccion();
            avancesSeguidos = 0;
        }
    }

    bool disparaEn(int) override {
        return false;
    }

    int puntos() override {
        return 20;
    }
};

class Nodriza : public Enemigo {
public:
    Nodriza(Vector2D posicionInicial) : Enemigo(posicionInicial, 3) {}

    char caracter() override {
        if (vidasRestantes() == 3) {
            return 'N';
        }
        return 'n';
    }

    void avanzar(int cuadro) override {
        if (cuadro % 3 != 0) {
            return;
        }
        Vector2D actual = posicion();
        int siguienteX = actual.getX() + getDireccion();
        if (siguienteX < 0 || siguienteX >= ANCHO_CAMPO) {
            cambiarDireccion();
            siguienteX = actual.getX() + getDireccion();
        }
        moverA(Vector2D(siguienteX, actual.getY()));
    }

    bool disparaEn(int cuadro) override {
        return cuadro % 15 == 0;
    }

    int puntos() override {
        return 100;
    }
};

class EnemigoCentinela : public Enemigo {
public:
    EnemigoCentinela(Vector2D posicionInicial) : Enemigo(posicionInicial, 2) {}

    char caracter() override {
        return 'S';
    }

    void avanzar(int cuadro) override {
        if (cuadro % 4 != 0) {
            return;
        }
        Vector2D actual = posicion();
        int siguienteX = actual.getX() + getDireccion();
        if (siguienteX < 0 || siguienteX >= ANCHO_CAMPO) {
            cambiarDireccion();
            siguienteX = actual.getX() + getDireccion();
        }
        moverA(Vector2D(siguienteX, actual.getY()));
    }

    bool disparaEn(int cuadro) override {
        return cuadro % 25 == 0;
    }

    int puntos() override {
        return 40;
    }
};

class Arma {
private:
    int cadencia;
    int ultimoDisparo;
public:
    Arma(int cuadros = 5) {
        cadencia = 1;
        ultimoDisparo = -5;
        cambiarCadencia(cuadros);
        ultimoDisparo = -cadencia;
    }
    void cambiarCadencia(int cuadros) {
        if (cuadros < 1) {
            throw std::invalid_argument("cadencia menor que 1");
        }
        cadencia = cuadros;
    }
    int getCadencia() {
        return cadencia;
    }
    bool disparar(int cuadro) {
        if (cuadro - ultimoDisparo < cadencia) {
            return false;
        }
        ultimoDisparo = cuadro;
        return true;
    }
};

class NaveJugador : public Entidad {
private:
    Arma arma;
public:
    NaveJugador() : Entidad(Vector2D(30, FILA_NAVE), 3) {}
    char caracter() override {
        return 'A';
    }
    void avanzar(int) override {}
    void izquierda() {
        if (posicion().getX() > 0) {
            moverA(posicion() + Vector2D(-1, 0));
        }
    }
    void derecha() {
        if (posicion().getX() < ANCHO_CAMPO - 1) {
            moverA(posicion() + Vector2D(1, 0));
        }
    }
    bool disparar(int ultimoCuadro) {
        return arma.disparar(ultimoCuadro);
    }
};

class Proyectil : public Entidad {
private:
    bool deJugador;
public:
    Proyectil(Vector2D inicial, bool delJugador) : Entidad(inicial, 1) {
        deJugador = delJugador;
    }
    char caracter() override {
        return deJugador ? '|' : '!';
    }
    bool esDelJugador() {
        return deJugador;
    }
    void avanzar(int) override {
        moverA(posicion() + Vector2D(0, deJugador ? -1 : 1));
    }
};
