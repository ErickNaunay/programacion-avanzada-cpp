#pragma once

#include <string>
#include <utility>
#include <vector>
#include <stdexcept>

#include "enemigos.h"

class Nivel {
public:
    explicit Nivel(std::vector<std::string> nuevaDescripcion)
        : descripcion(std::move(nuevaDescripcion)) {
        validar();
    }

    Nivel(const Nivel&) = delete;
    Nivel& operator=(const Nivel&) = delete;

    Nivel(Nivel&& otro) noexcept = default;
    Nivel& operator=(Nivel&& otro) noexcept = default;

    const std::vector<std::string>& getDescripcion() const {
        return descripcion;
    }

private:
    std::vector<std::string> descripcion;

    void validar() const {
        if (descripcion.empty() || descripcion.size() > 18) {
            throw std::invalid_argument("cantidad de filas invalida");
        }

        for (const std::string& fila : descripcion) {
            if (fila.size() != 60) {
                throw std::invalid_argument("fila de largo distinto a 60");
            }

            for (char caracter : fila) {
                if (caracter != ' ' && caracter != '#' && !esCaracterDeEnemigo(caracter)) {
                    throw std::invalid_argument("caracter desconocido en el nivel");
                }
            }
        }
    }
};
