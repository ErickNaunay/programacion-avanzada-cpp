#pragma once

#include <memory>
#include <optional>

#include "entidad.h"

class Enemigo : public Entidad {
public:
    Enemigo(Vector2D posicionInicial, int vidasIniciales)
        : Entidad(posicionInicial, vidasIniciales) {
    }

    virtual ~Enemigo() = default;

    void actualizar(int cuadro) override {
        mover(cuadro);
    }

    virtual void mover(int cuadro) = 0;
    virtual bool debeDisparar(int cuadro) const = 0;
    virtual int puntos() const = 0;
};

class EnemigoRaso : public Enemigo {
public:
    EnemigoRaso(Vector2D posicionInicial)
        : Enemigo(posicionInicial, 1),
          direccion(1),
          columnaInicial(posicionInicial.getX()) {
    }

    char simbolo() const override {
        return 'W';
    }

    void mover(int cuadro) override {
        if (cuadro % 10 != 0) {
            return;
        }

        int siguiente = posicion.getX() + direccion;

        if (siguiente < 0 || siguiente >= 60) {
            posicion = Vector2D(posicion.getX(), posicion.getY() + 1);
            direccion = -direccion;
        } else {
            posicion = Vector2D(siguiente, posicion.getY());
        }
    }

    bool debeDisparar(int cuadro) const override {
        return (cuadro + columnaInicial) % 60 == 0;
    }

    int puntos() const override {
        return 10;
    }

private:
    int direccion;
    int columnaInicial;
};

class EnemigoZigzag : public Enemigo {
public:
    EnemigoZigzag(Vector2D posicionInicial)
        : Enemigo(posicionInicial, 1),
          direccion(1),
          avances(0) {
    }

    char simbolo() const override {
        return 'M';
    }

    void mover(int cuadro) override {
        if (cuadro % 5 != 0) {
            return;
        }

        int siguiente = posicion.getX() + direccion;

        if (siguiente < 0 || siguiente >= 60) {
            direccion = -direccion;
            avances = 0;
            return;
        }

        posicion = Vector2D(siguiente, posicion.getY());
        avances++;

        if (avances == 4) {
            direccion = -direccion;
            posicion = Vector2D(posicion.getX(), posicion.getY() + 1);
            avances = 0;
        }
    }

    bool debeDisparar(int) const override {
        return false;
    }

    int puntos() const override {
        return 20;
    }

private:
    int direccion;
    int avances;
};

class Nodriza : public Enemigo {
public:
    Nodriza(Vector2D posicionInicial)
        : Enemigo(posicionInicial, 3),
          direccion(1) {
    }

    char simbolo() const override {
        return vidas == 3 ? 'N' : 'n';
    }

    void mover(int cuadro) override {
        if (cuadro % 3 != 0) {
            return;
        }

        int siguiente = posicion.getX() + direccion;

        if (siguiente < 0 || siguiente >= 60) {
            direccion = -direccion;
            siguiente = posicion.getX() + direccion;
        }

        posicion = Vector2D(siguiente, posicion.getY());
    }

    bool debeDisparar(int cuadro) const override {
        return cuadro % 15 == 0;
    }

    int puntos() const override {
        return 100;
    }

private:
    int direccion;
};

class EnemigoFantasma : public Enemigo {
public:
    EnemigoFantasma(Vector2D posicionInicial)
        : Enemigo(posicionInicial, 2),
          direccion(1) {
    }

    char simbolo() const override {
        return 'X';
    }

    void mover(int cuadro) override {
        if (cuadro % 4 != 0) {
            return;
        }

        int siguiente = posicion.getX() + direccion;

        if (siguiente < 0 || siguiente >= 60) {
            direccion = -direccion;
            posicion = Vector2D(posicion.getX(), posicion.getY() + 1);
        } else {
            posicion = Vector2D(siguiente, posicion.getY());
        }
    }

    bool debeDisparar(int cuadro) const override {
        return cuadro % 30 == 0;
    }

    int puntos() const override {
        return 50;
    }

private:
    int direccion;
};

inline bool esCaracterDeEnemigo(char caracter) {
    return caracter == 'W' ||
           caracter == 'M' ||
           caracter == 'N' ||
           caracter == 'X';
}

inline std::optional<std::unique_ptr<Enemigo>>
crearEnemigo(char caracter, Vector2D posicion) {
    if (caracter == 'W') {
        return std::make_unique<EnemigoRaso>(posicion);
    }

    if (caracter == 'M') {
        return std::make_unique<EnemigoZigzag>(posicion);
    }

    if (caracter == 'N') {
        return std::make_unique<Nodriza>(posicion);
    }

    if (caracter == 'X') {
        return std::make_unique<EnemigoFantasma>(posicion);
    }

    return std::nullopt;
}