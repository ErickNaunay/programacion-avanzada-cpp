// Lee las filas del nivel y rechaza tamanos o caracteres invalidos.
#pragma once

#include "Enemigos.h"

#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

class Nivel {
private:
    std::vector<std::string> filas;

public:
    explicit Nivel(std::vector<std::string> filas) : filas(std::move(filas)) {
        if (this->filas.empty() || this->filas.size() > 18) {
            throw std::invalid_argument("cantidad de filas invalida");
        }
        for (const std::string& fila : this->filas) {
            if (fila.size() != 60) {
                throw std::invalid_argument("fila de largo distinto a 60");
            }
            for (char simbolo : fila) {
                if (simbolo != ' ' && simbolo != '#' && !esTipoEnemigo(simbolo)) {
                    throw std::invalid_argument("caracter desconocido en el nivel");
                }
            }
        }
    }

    Nivel(const Nivel&) = delete;
    Nivel& operator=(const Nivel&) = delete;
    Nivel(Nivel&&) noexcept = default;
    Nivel& operator=(Nivel&&) noexcept = default;

    const std::vector<std::string>& getFilas() const { return filas; }
};
