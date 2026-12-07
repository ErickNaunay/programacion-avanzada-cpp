
#pragma once
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "enemigos.h"

class Nivel {
private:
    Grilla<int> bunkers;
    std::vector<std::unique_ptr<Enemigo>> enemigos;

public:
    explicit Nivel(const std::vector<std::string>& filas)
        : bunkers(60, 20) {

        if (filas.empty() || filas.size() > 18) {
            throw std::invalid_argument(
                "cantidad de filas invalida"
            );
        }

        for (const std::string& fila : filas) {
            if (fila.size() != 60) {
                throw std::invalid_argument(
                    "fila de largo distinto a 60"
                );
            }
        }

        for (int y = 0; y < static_cast<int>(filas.size()); y++) {
            for (int x = 0; x < 60; x++) {
                char caracter = filas[y][x];

                if (caracter == ' ') {
                    continue;
                }

                if (caracter == '#') {
                    bunkers.at(x, y) = 3;
                }
                else if (caracter == 'W') {
                    enemigos.push_back(
                        std::make_unique<EnemigoRaso>(
                            Vector2D(x, y)
                        )
                    );
                }
                else if (caracter == 'M') {
                    enemigos.push_back(
                        std::make_unique<EnemigoZigzag>(
                            Vector2D(x, y)
                        )
                    );
                }
                else if (caracter == 'N') {
                    enemigos.push_back(
                        std::make_unique<Nodriza>(
                            Vector2D(x, y)
                        )
                    );
                }
                else {
                    throw std::invalid_argument(
                        "caracter desconocido en el nivel"
                    );
                }
            }
        }
    }

    Nivel(const Nivel&) = delete;
    Nivel& operator=(const Nivel&) = delete;

    Nivel(Nivel&&) noexcept = default;
    Nivel& operator=(Nivel&&) noexcept = default;

    Grilla<int>& getBunkers() {
        return bunkers;
    }

    const Grilla<int>& getBunkers() const {
        return bunkers;
    }

    std::vector<std::unique_ptr<Enemigo>>& getEnemigos() {
        return enemigos;
    }

    const std::vector<std::unique_ptr<Enemigo>>& getEnemigos() const {
        return enemigos;
    }

    int cantidadEnemigos() const {
        return static_cast<int>(enemigos.size());
    }
};
