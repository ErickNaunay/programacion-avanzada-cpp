#pragma once

#include "Entidad.h"

#include <algorithm>
#include <functional>
#include <map>
#include <memory>
#include <stdexcept>
#include <vector>

// Base de todos los enemigos: controla vidas, puntos e impactos.
class Enemigo : public Entidad {
private:
    int vidas;
    int puntos;

public:
    Enemigo(Vector2D lugarInicial, int vidas, int puntos)
        : Entidad(lugarInicial), vidas(vidas), puntos(puntos) {
        if (vidas < 1 || puntos < 0) {
            throw std::invalid_argument("enemigo invalido");
        }
    }

    virtual ~Enemigo() = default;

    void recibirImpacto() override {
        if (vidas > 0) {
            --vidas;
        }
    }

    int getVidas() const { return vidas; }
    int getPuntos() const { return puntos; }
    bool estaVivo() const { return vidas > 0; }
    virtual std::vector<Vector2D> generarDisparos(int cuadro) const = 0;
};

// Raso (W): avanza cada 10 cuadros y dispara segun su columna inicial.
class EnemigoRaso : public Enemigo {
private:
    int direccion = 1;
    int columnaInicial;

public:
    explicit EnemigoRaso(Vector2D lugarInicial)
        : Enemigo(lugarInicial, 1, 10), columnaInicial(lugarInicial.getX()) {}

    char simbolo() const override { return 'W'; }

    void mover(int cuadro, int) override {
        if (cuadro % 10 != 0) return;
        int siguiente = lugar.getX() + direccion;
        if (siguiente < 0 || siguiente >= 60) {
            lugar = lugar + Vector2D(0, 1);
            direccion = -direccion;
        } else {
            lugar = lugar + Vector2D(direccion, 0);
        }
    }

    std::vector<Vector2D> generarDisparos(int cuadro) const override {
        if ((cuadro + columnaInicial) % 60 == 0) {
            return {lugar + Vector2D(0, 1)};
        }
        return {};
    }
};

// Zigzag (M): cambia de direccion y baja; no dispara.
class EnemigoZigzag : public Enemigo {
private:
    int direccion = 1;
    int avances = 0;

public:
    explicit EnemigoZigzag(Vector2D lugarInicial)
        : Enemigo(lugarInicial, 1, 20) {}

    char simbolo() const override { return 'M'; }

    void mover(int cuadro, int) override {
        if (cuadro % 5 != 0) return;
        int siguiente = lugar.getX() + direccion;
        if (siguiente < 0 || siguiente >= 60) {
            direccion = -direccion;
            avances = 0;
            return;
        }
        lugar = lugar + Vector2D(direccion, 0);
        ++avances;
        if (avances == 4) {
            direccion = -direccion;
            avances = 0;
            lugar = lugar + Vector2D(0, 1);
        }
    }

    std::vector<Vector2D> generarDisparos(int) const override { return {}; }
};

// Nodriza (N): tiene 3 vidas, rebota y dispara cada 15 cuadros.
class Nodriza : public Enemigo {
private:
    int direccion = 1;

public:
    explicit Nodriza(Vector2D lugarInicial)
        : Enemigo(lugarInicial, 3, 100) {}

    char simbolo() const override { return getVidas() == 3 ? 'N' : 'n'; }

    void mover(int cuadro, int) override {
        if (cuadro % 3 != 0) return;
        int siguiente = lugar.getX() + direccion;
        if (siguiente < 0 || siguiente >= 60) {
            direccion = -direccion;
        }
        lugar = lugar + Vector2D(direccion, 0);
    }

    std::vector<Vector2D> generarDisparos(int cuadro) const override {
        if (cuadro % 15 == 0) {
            return {lugar + Vector2D(0, 1)};
        }
        return {};
    }
};

// Enemigo especial /tp: se muestra como T y ataca cada 20 cuadros.
class EnemigoTP : public Enemigo {
public:
    explicit EnemigoTP(Vector2D lugarInicial)
        : Enemigo(lugarInicial, 2, 50) {}

    char simbolo() const override { return 'T'; }

    // Se teletransporta cerca de la nave cada 20 cuadros.
    void mover(int cuadro, int columnaNave) override {
        if (cuadro % 20 != 0) return;
        int destino = columnaNave < 30 ? columnaNave + 6 : columnaNave - 6;
        destino = std::clamp(destino, 1, 58);
        lugar = Vector2D(destino, lugar.getY());
    }

    // Lanza 3 proyectiles hacia abajo al teletransportarse.
    std::vector<Vector2D> generarDisparos(int cuadro) const override {
        if (cuadro % 20 != 0) return {};
        return {
            lugar + Vector2D(-1, 1),
            lugar + Vector2D(0, 1),
            lugar + Vector2D(1, 1)
        };
    }
};

// Tabla que relaciona cada letra del nivel con su clase de enemigo.
using FabricaEnemigo = std::function<std::unique_ptr<Enemigo>(Vector2D)>;

inline const std::map<char, FabricaEnemigo>& fabricasDeEnemigos() {
    static const std::map<char, FabricaEnemigo> fabricas = {
        {'W', [](Vector2D p) { return std::make_unique<EnemigoRaso>(p); }},
        {'M', [](Vector2D p) { return std::make_unique<EnemigoZigzag>(p); }},
        {'N', [](Vector2D p) { return std::make_unique<Nodriza>(p); }},
        {'T', [](Vector2D p) { return std::make_unique<EnemigoTP>(p); }}
    };
    return fabricas;
}

inline bool esTipoEnemigo(char simbolo) {
    return fabricasDeEnemigos().count(simbolo) != 0;
}

inline std::unique_ptr<Enemigo> crearEnemigo(char simbolo, Vector2D posicion) {
    auto encontrado = fabricasDeEnemigos().find(simbolo);
    if (encontrado == fabricasDeEnemigos().end()) {
        throw std::invalid_argument("caracter desconocido en el nivel");
    }
    return encontrado->second(posicion);
}
