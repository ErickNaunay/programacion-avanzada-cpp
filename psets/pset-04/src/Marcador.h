// Guarda los puntos y los resultados de las partidas terminadas.
#pragma once

#include <algorithm>
#include <optional>
#include <stdexcept>
#include <vector>

class Marcador {
private:
    int puntos = 0;
    std::vector<int> puntajesFinales;

public:
    int getPuntos() const { return puntos; }

    void sumar(int cantidad) {
        if (cantidad < 0) {
            throw std::invalid_argument("puntos negativos");
        }
        puntos += cantidad;
    }

    void nuevaPartida() { puntos = 0; }
    void terminarPartida() { puntajesFinales.push_back(puntos); }
    int partidasTerminadas() const { return static_cast<int>(puntajesFinales.size()); }

    std::optional<int> mejorPuntaje() const {
        if (puntajesFinales.empty()) return std::nullopt;
        return *std::max_element(puntajesFinales.begin(), puntajesFinales.end());
    }
};
