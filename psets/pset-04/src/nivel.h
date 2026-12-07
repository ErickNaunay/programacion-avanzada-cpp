#pragma once

#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "fabrica_enemigos.h"

class Nivel {
public:
    explicit Nivel(std::vector<std::string> filas) {
        if (filas.empty() || filas.size() > 18) {
            throw std::invalid_argument("cantidad de filas invalida");
        }
        for (const std::string& fila : filas) {
            if (fila.size() != 60) {
                throw std::invalid_argument("fila de largo distinto a 60");
            }
            for (char c : fila) {
                if (!esCaracterValido(c)) {
                    throw std::invalid_argument("caracter desconocido en el nivel");
                }
            }
        }
        this->filas = std::move(filas);
    }

    Nivel(const Nivel&) = delete;
    Nivel& operator=(const Nivel&) = delete;
    Nivel(Nivel&&) = default;
    Nivel& operator=(Nivel&&) = default;

    int getAltura() const {
        return static_cast<int>(filas.size());
    }

    char caracterEn(int fila, int columna) const {
        return filas[fila][columna];
    }

private:
    static bool esCaracterValido(char c) {
        return c == ' ' || c == '#' || esCaracterDeEnemigo(c);
    }

    std::vector<std::string> filas;
};
