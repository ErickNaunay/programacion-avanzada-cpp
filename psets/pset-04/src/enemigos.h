
#pragma once
#include "entidad.h"

class Enemigo : public Entidad {
protected:
    int vidas;
    int puntos;
    int columnaInicial;
    int direccion;

public:
    Enemigo(Vector2D posicion, int vidas, int puntos)
        : Entidad(posicion),
          vidas(vidas),
          puntos(puntos),
          columnaInicial(posicion.getX()),
          direccion(1) {
    }

    void recibirImpacto(int dano) override {
        if (dano > 0) {
            vidas -= dano;
            if (vidas < 0) {
                vidas = 0;
            }
        }
    }

    int getVidas() const {
        return vidas;
    }

    bool estaDestruido() const {
        return vidas == 0;
    }

    int getPuntos() const {
        return puntos;
    }

    virtual void mover(int cuadro) = 0;
    virtual bool debeDisparar(int cuadro) const = 0;
    virtual char getSimbolo() const = 0;

    void actualizar() override {
}

    void dibujar(Grilla<char>& pantalla) const override {
        pantalla.at(posicion.getX(), posicion.getY()) = getSimbolo();
    }

    virtual ~Enemigo() = default;
};

class EnemigoRaso : public Enemigo {
public:
    explicit EnemigoRaso(Vector2D posicion)
        : Enemigo(posicion, 1, 10) {
    }

    void mover(int cuadro) override {
        if (cuadro % 10 != 0) {
            return;
        }

        int siguiente = posicion.getX() + direccion;

        if (siguiente < 0 || siguiente >= 60) {
            direccion *= -1;
            posicion = posicion + Vector2D(0, 1);
        } else {
            posicion = posicion + Vector2D(direccion, 0);
        }
    }

    bool debeDisparar(int cuadro) const override {
        return (cuadro + columnaInicial) % 60 == 0;
    }

    char getSimbolo() const override {
        return 'W';
    }
};

class EnemigoZigzag : public Enemigo {
private:
    int avances;

public:
    explicit EnemigoZigzag(Vector2D posicion)
        : Enemigo(posicion, 1, 20),
          avances(0) {
    }

    void mover(int cuadro) override {
        if (cuadro % 5 != 0) {
            return;
        }

        int siguiente = posicion.getX() + direccion;

        if (siguiente < 0 || siguiente >= 60) {
            direccion *= -1;
            avances = 0;
            return;
        }

        posicion = posicion + Vector2D(direccion, 0);
        avances++;

        if (avances == 4) {
            direccion *= -1;
            avances = 0;
            posicion = posicion + Vector2D(0, 1);
        }
    }

    bool debeDisparar(int) const override {
        return false;
    }

    char getSimbolo() const override {
        return 'M';
    }
};

class Nodriza : public Enemigo {
public:
    explicit Nodriza(Vector2D posicion)
        : Enemigo(posicion, 3, 100) {
    }

    void mover(int cuadro) override {
        if (cuadro % 3 != 0) {
            return;
        }

        int siguiente = posicion.getX() + direccion;

        if (siguiente < 0 || siguiente >= 60) {
            direccion *= -1;
        }

        posicion = posicion + Vector2D(direccion, 0);
    }

    bool debeDisparar(int cuadro) const override {
        return cuadro % 15 == 0;
    }

    char getSimbolo() const override {
        return vidas == 3 ? 'N' : 'n';
    }
};
