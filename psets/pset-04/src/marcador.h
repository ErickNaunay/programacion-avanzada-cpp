#pragma once

#include <algorithm>
#include <optional>
#include <stdexcept>
#include <vector>

class Marcador {
public:
    int getPuntos() const {
        return puntos;
    }

    // Lanza sin cambiar el puntaje si los puntos son negativos.
    void sumar(int cantidad) {
        if (cantidad < 0) {
            throw std::invalid_argument("puntos negativos");
        }
        puntos += cantidad;
    }

    // Guarda el puntaje de la partida que termino.
    void terminarPartida() {
        finales.push_back(puntos);
    }

    void reiniciar() {
        puntos = 0;
    }

    int partidasTerminadas() const {
        return static_cast<int>(finales.size());
    }

    // Vacio si no termino ninguna partida.
    std::optional<int> mejorPuntaje() const {
        auto mejor = std::max_element(finales.begin(), finales.end());
        if (mejor == finales.end()) {
            return std::nullopt;
        }
        return *mejor;
    }

private:
    int puntos = 0;
    std::vector<int> finales;
};
