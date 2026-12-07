#pragma once

#include <memory>
#include <stdexcept>

#include "enemigo.h"

class EnemigoRaso : public Enemigo {
public:
    explicit EnemigoRaso(Vector2D posicionInicial)
        : Enemigo(posicionInicial), direccion(1), columnaInicial(posicionInicial.getX()), vidas(1) {}

    void mover(int cuadro) override {
        if (cuadro % 10 != 0) {
            return;
        }
        int siguienteX = posicion.getX() + direccion;
        if (siguienteX < 0 || siguienteX >= 60) {
            posicion = Vector2D(posicion.getX(), posicion.getY() + 1);
            direccion = -direccion;
        } else {
            posicion = Vector2D(siguienteX, posicion.getY());
        }
    }

    bool debeDisparar(int cuadro) const override {
        return (cuadro + columnaInicial) % 60 == 0;
    }

    int puntos() const override { return 10; }
    char simbolo() const override { return 'W'; }

    void recibirImpacto() override {
        vidas--;
        if (vidas <= 0) {
            destruida = true;
        }
    }

private:
    int direccion;
    int columnaInicial;
    int vidas;
};

class EnemigoZigzag : public Enemigo {
public:
    explicit EnemigoZigzag(Vector2D posicionInicial)
        : Enemigo(posicionInicial), direccion(1), avancesSeguidos(0), vidas(1) {}

    void mover(int cuadro) override {
        if (cuadro % 5 != 0) {
            return;
        }

        int siguienteX = posicion.getX() + direccion;
        if (siguienteX < 0 || siguienteX >= 60) {
            direccion = -direccion;
            avancesSeguidos = 0;
            return;
        }

        posicion = Vector2D(siguienteX, posicion.getY());
        avancesSeguidos++;

        if (avancesSeguidos == 4) {
            direccion = -direccion;
            posicion = Vector2D(posicion.getX(), posicion.getY() + 1);
            avancesSeguidos = 0;
        }
    }

    bool debeDisparar(int) const override { return false; }
    int puntos() const override { return 20; }
    char simbolo() const override { return 'M'; }

    void recibirImpacto() override {
        vidas--;
        if (vidas <= 0) {
            destruida = true;
        }
    }

private:
    int direccion;
    int avancesSeguidos;
    int vidas;
};

class Nodriza : public Enemigo {
public:
    explicit Nodriza(Vector2D posicionInicial)
        : Enemigo(posicionInicial), direccion(1), vidas(3) {}

    void mover(int cuadro) override {
        if (cuadro % 3 != 0) {
            return;
        }

        int siguienteX = posicion.getX() + direccion;
        if (siguienteX < 0 || siguienteX >= 60) {
            direccion = -direccion;
            siguienteX = posicion.getX() + direccion;
        }
        posicion = Vector2D(siguienteX, posicion.getY());
    }

    bool debeDisparar(int cuadro) const override {
        return cuadro % 15 == 0;
    }

    int puntos() const override { return 100; }
    char simbolo() const override { return vidas == 3 ? 'N' : 'n'; }

    void recibirImpacto() override {
        vidas--;
        if (vidas <= 0) {
            destruida = true;
        }
    }

    int getVidas() const { return vidas; }

private:
    int direccion;
    int vidas;
};

// Extension elegida: EnemigoFantasma (X).
// Tiene 2 vidas, vale 50 puntos, baja una fila cada 20 cuadros y dispara
// cada 40 cuadros. No requiere cambios en Juego: solo existe aqui y en la
// conversion de caracter a enemigo.
class EnemigoFantasma : public Enemigo {
public:
    explicit EnemigoFantasma(Vector2D posicionInicial)
        : Enemigo(posicionInicial), vidas(2) {}

    void mover(int cuadro) override {
        if (cuadro % 20 == 0) {
            posicion = Vector2D(posicion.getX(), posicion.getY() + 1);
        }
    }

    bool debeDisparar(int cuadro) const override {
        return cuadro % 40 == 0;
    }

    int puntos() const override { return 50; }
    char simbolo() const override { return 'X'; }

    void recibirImpacto() override {
        vidas--;
        if (vidas <= 0) {
            destruida = true;
        }
    }

private:
    int vidas;
};

inline bool esCaracterDeEnemigo(char caracter) {
    return caracter == 'W' || caracter == 'M' || caracter == 'N' || caracter == 'X';
}

inline std::unique_ptr<Enemigo> crearEnemigo(char caracter, Vector2D posicion) {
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
    throw std::invalid_argument("caracter desconocido en el nivel");
}
