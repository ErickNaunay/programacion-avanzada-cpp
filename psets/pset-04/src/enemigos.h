#pragma once

#include "entidad.h"

class Enemigo : public Entidad {
protected:
    int direccion_ = 1; // 1 = derecha, -1 = izquierda

public:
    Enemigo(Vector2D pos, int vidas) : Entidad(pos, vidas) {}
    virtual ~Enemigo() = default;

    virtual int puntos() const = 0;
    virtual bool debeDisparar(int cuadro) const = 0;
};

// W: Raso (1 vida, 10 pts)
class EnemigoRaso : public Enemigo {
private:
    int columnaInicial_;

public:
    explicit EnemigoRaso(Vector2D pos)
        : Enemigo(pos, 1), columnaInicial_(pos.x) {}

    int puntos() const override { return 10; }

    void dibujar(Grilla<char>& pantalla) const override {
        if (estaViva()) {
            pantalla.at(pos_.x, pos_.y) = 'W';
        }
    }

    void actualizar(int cuadro) override {
        if (cuadro % 10 != 0) {
            return;
        }
        int siguienteX = pos_.x + direccion_;
        if (siguienteX < 0 || siguienteX >= 60) {
            pos_.y += 1;
            direccion_ = -direccion_;
        } else {
            pos_.x = siguienteX;
        }
    }

    bool debeDisparar(int cuadro) const override {
        return (cuadro + columnaInicial_) % 60 == 0;
    }
};

// M: Zigzag (1 vida, 20 pts, no dispara)
class EnemigoZigzag : public Enemigo {
private:
    int pasosSeguidos_ = 0;

public:
    explicit EnemigoZigzag(Vector2D pos) : Enemigo(pos, 1) {}

    int puntos() const override { return 20; }

    void dibujar(Grilla<char>& pantalla) const override {
        if (estaViva()) {
            pantalla.at(pos_.x, pos_.y) = 'M';
        }
    }

    void actualizar(int cuadro) override {
        if (cuadro % 5 != 0) {
            return;
        }
        if (pasosSeguidos_ == 4) {
            direccion_ = -direccion_;
            pos_.y += 1;
            pasosSeguidos_ = 0;
            return;
        }
        int siguienteX = pos_.x + direccion_;
        if (siguienteX < 0 || siguienteX >= 60) {
            direccion_ = -direccion_;
            pasosSeguidos_ = 0;
        } else {
            pos_.x = siguienteX;
            pasosSeguidos_++;
        }
    }

    bool debeDisparar(int /*cuadro*/) const override {
        return false;
    }
};

// N: Nodriza (3 vidas, 100 pts, nunca baja, dispara cada 15 cuadros)
class Nodriza : public Enemigo {
public:
    explicit Nodriza(Vector2D pos) : Enemigo(pos, 3) {}

    int puntos() const override { return 100; }

    void dibujar(Grilla<char>& pantalla) const override {
        if (estaViva()) {
            pantalla.at(pos_.x, pos_.y) = (vidas_ == 3) ? 'N' : 'n';
        }
    }

    void actualizar(int cuadro) override {
        if (cuadro % 3 != 0) {
            return;
        }
        int siguienteX = pos_.x + direccion_;
        if (siguienteX < 0 || siguienteX >= 60) {
            direccion_ = -direccion_;
            pos_.x += direccion_;
        } else {
            pos_.x = siguienteX;
        }
    }

    bool debeDisparar(int cuadro) const override {
        return cuadro % 15 == 0;
    }
};

// V: Interceptor (Extension propia: 2 vidas, 50 pts, avanza cada 4 cuadros y dispara cada 25)
class EnemigoInterceptor : public Enemigo {
public:
    explicit EnemigoInterceptor(Vector2D pos) : Enemigo(pos, 2) {}

    int puntos() const override { return 50; }

    void dibujar(Grilla<char>& pantalla) const override {
        if (estaViva()) {
            pantalla.at(pos_.x, pos_.y) = 'V';
        }
    }

    void actualizar(int cuadro) override {
        if (cuadro % 4 != 0) {
            return;
        }
        int siguienteX = pos_.x + direccion_;
        if (siguienteX < 0 || siguienteX >= 60) {
            pos_.y += 1;
            direccion_ = -direccion_;
        } else {
            pos_.x = siguienteX;
        }
    }

    bool debeDisparar(int cuadro) const override {
        return cuadro % 25 == 0;
    }
};