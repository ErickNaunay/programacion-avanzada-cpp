#pragma once

#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

class Nivel {
private:
    std::vector<std::string> filas_;

public:
    explicit Nivel(std::vector<std::string> filas) {
        if (filas.empty() || filas.size() > 18) {
            throw std::invalid_argument("cantidad de filas invalida");
        }
        for (const auto& fila : filas) {
            if (fila.size() != 60) {
                throw std::invalid_argument("fila de largo distinto a 60");
            }
            for (char c : fila) {
                if (c != ' ' && c != '#' && c != 'W' && c != 'M' && c != 'N' && c != 'V') {
                    throw std::invalid_argument("caracter desconocido en el nivel");
                }
            }
        }
        filas_ = std::move(filas);
    }

    // No se copia, solo se mueve
    Nivel(const Nivel&) = delete;
    Nivel& operator=(const Nivel&) = delete;

    Nivel(Nivel&&) noexcept = default;
    Nivel& operator=(Nivel&&) noexcept = default;

    const std::vector<std::string>& filas() const {
        return filas_;
    }
};