#pragma once

#include <algorithm>
#include <optional>
#include <stdexcept>
#include <vector>

class Marcador {
private:
    int puntos;
    std::vector<int> terminadas;
public:
    Marcador() {
        puntos = 0;
    }
    void sumar(int cantidad) {
        if (cantidad < 0) {
            throw std::invalid_argument("puntos negativos");
        }
        puntos = puntos + cantidad;
    }
    int actual() {
        return puntos;
    }
    void terminar() {
        terminadas.push_back(puntos);
    }
    void nuevaPartida() {
        puntos = 0;
    }
    int partidasTerminadas() {
        return static_cast<int>(terminadas.size());
    }
    std::optional<int> mejor() {
        if (terminadas.empty()) {
            return std::nullopt;
        }
        return *std::max_element(terminadas.begin(), terminadas.end());
    }
};
