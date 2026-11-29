#pragma once

#include <algorithm>
#include <optional>
#include <stdexcept>
#include <vector>

class Marcador {
public:
    Marcador()
        : actual(0) {
    }

    void reiniciarPartida() {
        actual = 0;
    }

    void sumar(int puntos) {
        if (puntos < 0) {
            throw std::invalid_argument("puntos negativos");
        }

        actual += puntos;
    }

    int getActual() const {
        return actual;
    }

    void terminarPartida() {
        terminados.push_back(actual);
    }

    int partidasTerminadas() const {
        return static_cast<int>(terminados.size());
    }

    std::optional<int> mejorPuntaje() const {
        if (terminados.empty()) {
            return std::nullopt;
        }

        return *std::max_element(terminados.begin(), terminados.end());
    }

private:
    int actual;
    std::vector<int> terminados;
};