#pragma once

#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "enemigos.h"

class Nivel {
public:
    Nivel(std::vector<std::string> filasIniciales) {
        if (filasIniciales.empty() || filasIniciales.size() > 18) {
            throw std::invalid_argument("cantidad de filas invalida");
        }

        for (const std::string& fila : filasIniciales) {
            if (fila.size() != 60) {
                throw std::invalid_argument("fila de largo distinto a 60");
            }

            for (char caracter : fila) {
                if (caracter != ' ' &&
                    caracter != '#' &&
                    !esCaracterDeEnemigo(caracter)) {
                    throw std::invalid_argument("caracter desconocido en el nivel");
                }
            }
        }

        filas = std::move(filasIniciales);
    }

    Nivel(const Nivel&) = delete;
    Nivel& operator=(const Nivel&) = delete;

    Nivel(Nivel&&) noexcept = default;
    Nivel& operator=(Nivel&&) noexcept = default;

    const std::vector<std::string>& getFilas() const {
        return filas;
    }

private:
    std::vector<std::string> filas;
}; 