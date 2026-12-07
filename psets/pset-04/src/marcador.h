#pragma once

#include <vector>
#include <optional>
#include <algorithm>
#include <stdexcept>
#include <cstddef>

class Marcador {
private:
    int puntos = 0;
    std::vector<int> historial;

public:
    int getPuntos() const {
        return puntos;
    }

    void sumarPuntos(int cantidad) {
        if (cantidad < 0) {
            throw std::invalid_argument(
                "puntos negativos");
        }

        puntos += cantidad;
    }

    void terminarPartida() {
        historial.push_back(puntos);
    }

    void reiniciar() {
        puntos = 0;
    }

    std::size_t partidasTerminadas() const {
        return historial.size();
    }

    const std::vector<int>& getHistorial() const {
        return historial;
    }

    std::optional<int> mejorPuntaje() const {
        if (historial.empty()) {
            return std::nullopt;
        }

        return *std::max_element(
            historial.begin(),
            historial.end());
    }
};