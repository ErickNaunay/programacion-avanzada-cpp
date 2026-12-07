#pragma once

#include <algorithm>
#include <optional>
#include <stdexcept>
#include <vector>

class Marcador {
public:
    Marcador() : puntaje(0) {}

    void sumarPuntos(int puntos) {
        if (puntos < 0) {
            throw std::invalid_argument("puntos negativos");
        }
        puntaje += puntos;
    }

    int getPuntaje() const { return puntaje; }

    void terminarPartida() {
        puntajesTerminados.push_back(puntaje);
    }

    void reiniciar() {
        puntaje = 0;
    }

    std::optional<int> mejorPuntaje() const {
        if (puntajesTerminados.empty()) {
            return std::nullopt;
        }
        auto it = std::max_element(puntajesTerminados.begin(), puntajesTerminados.end());
        return *it;
    }

    int partidasTerminadas() const {
        return static_cast<int>(puntajesTerminados.size());
    }

private:
    int puntaje;
    std::vector<int> puntajesTerminados;
};
