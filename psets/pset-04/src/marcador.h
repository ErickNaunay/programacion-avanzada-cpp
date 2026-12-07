
#pragma once
#include <algorithm>
#include <optional>
#include <stdexcept>
#include <vector>

class Marcador {
private:
    int puntaje;
    std::vector<int> partidasTerminadas;

public:
    Marcador() : puntaje(0) {
    }

    void sumar(int puntos) {
        if (puntos < 0) {
            throw std::invalid_argument("Puntos negativos");
        }

        puntaje += puntos;
    }

    int getPuntaje() const {
        return puntaje;
    }

    void reiniciar() {
        puntaje = 0;
    }

    void terminarPartida() {
        partidasTerminadas.push_back(puntaje);
    }

    std::optional<int> mejorPuntaje() const {
        if (partidasTerminadas.empty()) {
            return std::nullopt;
        }

        return *std::max_element(
            partidasTerminadas.begin(),
            partidasTerminadas.end()
        );
    }

    int partidasJugadas() const {
        return static_cast<int>(partidasTerminadas.size());
    }
};
