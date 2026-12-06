#pragma once

#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

#include "entidades.h"
#include "grilla.h"

class Nivel {
private:
    std::vector<std::unique_ptr<Enemigo>> enemigos;
    Grilla<int> bunkeres;
public:
    Nivel(std::vector<std::string> descripcion) : bunkeres(ANCHO_CAMPO, FILA_NAVE + 1) {
        if (descripcion.empty() || descripcion.size() > 18) {
            throw std::invalid_argument("cantidad de filas invalida");
        }

        for (int y = 0; y < static_cast<int>(descripcion.size()); y++) {
            if (descripcion[y].size() != ANCHO_CAMPO) {
                throw std::invalid_argument("fila de largo distinto a 60");
            }
            for (int x = 0; x < ANCHO_CAMPO; x++) {
                char caracter = descripcion[y][x];
                if (caracter == '#') {
                    bunkeres.at(x, y) = 3;
                } else if (caracter == 'W') {
                    enemigos.push_back(std::make_unique<EnemigoRaso>(Vector2D(x, y)));
                } else if (caracter == 'M') {
                    enemigos.push_back(std::make_unique<EnemigoZigzag>(Vector2D(x, y)));
                } else if (caracter == 'N') {
                    enemigos.push_back(std::make_unique<Nodriza>(Vector2D(x, y)));
                } else if (caracter == 'S') {
                    enemigos.push_back(std::make_unique<EnemigoCentinela>(Vector2D(x, y)));
                } else if (caracter != ' ') {
                    throw std::invalid_argument("caracter desconocido en el nivel");
                }
            }
        }
    }

    Nivel(const Nivel& otro) = delete;
    Nivel& operator=(const Nivel& otro) = delete;
    Nivel(Nivel&& otro) noexcept = default;
    Nivel& operator=(Nivel&& otro) noexcept = default;

    std::vector<std::unique_ptr<Enemigo>>& getEnemigos() {
        return enemigos;
    }

    Grilla<int>& getBunkeres() {
        return bunkeres;
    }
};
