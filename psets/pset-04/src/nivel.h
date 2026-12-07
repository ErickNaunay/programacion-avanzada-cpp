#pragma once

#include "enemigo.h"
#include "grilla.h"

#include <vector>
#include <string>
#include <memory>
#include <stdexcept>
#include <utility>

class Nivel {
private:
    std::vector<std::unique_ptr<Enemigo>> enemigos;
    Grilla<int> bunkeres;

public:
    static constexpr int ANCHO = 60;
    static constexpr int ALTO = 20;

    // Constructor
    Nivel(const std::vector<std::string>& descripcion)
        : bunkeres(ANCHO, ALTO) {

        if (descripcion.empty() ||
            descripcion.size() > 18) {

            throw std::invalid_argument(
                "cantidad de filas invalida");
        }

        for (std::size_t y = 0;
             y < descripcion.size(); y++) {

            const std::string& fila = descripcion[y];

            if (fila.size() != ANCHO) {
                throw std::invalid_argument(
                    "fila de largo distinto a 60");
            }

            for (int x = 0; x < ANCHO; x++) {

                Vector2D posicion(
                    x, static_cast<int>(y));

                switch (fila[x]) {

                    case ' ':
                        break;

                    case '#':
                        bunkeres.at(
                            x, static_cast<int>(y)) = 3;
                        break;

                    case 'W':
                        enemigos.push_back(
                            std::make_unique<EnemigoRaso>(
                                posicion));
                        break;

                    case 'M':
                        enemigos.push_back(
                            std::make_unique<EnemigoZigzag>(
                                posicion));
                        break;

                    case 'N':
                        enemigos.push_back(
                            std::make_unique<Nodriza>(
                                posicion));
                        break;

                    case 'C':
                        enemigos.push_back(
                            std::make_unique<EnemigoCentinela>(
                                posicion));
                        break;

                    default:
                        throw std::invalid_argument(
                            "caracter desconocido en el nivel");
                }
            }
        }
    }

    // Prohibir copias
    Nivel(const Nivel&) = delete;
    Nivel& operator=(const Nivel&) = delete;

    // Permitir movimiento
    Nivel(Nivel&&) noexcept = default;
    Nivel& operator=(Nivel&&) noexcept = default;

    // Consultar enemigos
    const std::vector<std::unique_ptr<Enemigo>>&
    getEnemigos() const {
        return enemigos;
    }

    // Consultar bunkeres
    const Grilla<int>& getBunkeres() const {
        return bunkeres;
    }

    // Transferir enemigos
    std::vector<std::unique_ptr<Enemigo>>
    extraerEnemigos() {
        return std::move(enemigos);
    }

    // Transferir bunkeres
    Grilla<int> extraerBunkeres() {
        return std::move(bunkeres);
    }
};