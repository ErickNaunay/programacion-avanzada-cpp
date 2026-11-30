#pragma once

#include <algorithm>
#include <optional>
#include <stdexcept>
#include <vector>

class Marcador {
private:
    int puntajeActual_ = 0;
    std::vector<int> puntajesTerminados_;

public:
    void sumar(int puntos) {
        if (puntos < 0) {
            throw std::invalid_argument("No se pueden sumar puntos negativos");
        }
        puntajeActual_ += puntos;
    }

    int puntaje() const {
        return puntajeActual_;
    }

    void registrarPartidaTerminada() {
        puntajesTerminados_.push_back(puntajeActual_);
    }

    void reiniciarActual() {
        puntajeActual_ = 0;
    }

    std::optional<int> mejorPuntaje() const {
        if (puntajesTerminados_.empty()) {
            return std::nullopt;
        }
        auto it = std::max_element(puntajesTerminados_.begin(), puntajesTerminados_.end());
        return *it;
    }

    int partidasTerminadas() const {
        return static_cast<int>(puntajesTerminados_.size());
    }
};