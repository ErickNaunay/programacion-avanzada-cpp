#pragma once

#include <stdexcept>

template <typename T>
class Grilla {
private:
    int ancho_;
    int alto_;
    T* datos_;

public:
    Grilla(int ancho, int alto, const T& valorInicial = T{})
        : ancho_(ancho), alto_(alto), datos_(nullptr) {
        if (ancho <= 0 || alto <= 0) {
            throw std::invalid_argument("Las dimensiones de la grilla deben ser positivas");
        }
        int total = ancho_ * alto_;
        datos_ = new T[total];
        for (int i = 0; i < total; i++) {
            datos_[i] = valorInicial;
        }
    }

    ~Grilla() {
        delete[] datos_;
    }

    // Prohibida la copia
    Grilla(const Grilla&) = delete;
    Grilla& operator=(const Grilla&) = delete;

    // Constructor de movimiento: deja el origen vacio
    Grilla(Grilla&& otro) noexcept
        : ancho_(otro.ancho_), alto_(otro.alto_), datos_(otro.datos_) {
        otro.ancho_ = 0;
        otro.alto_ = 0;
        otro.datos_ = nullptr;
    }

    // Asignacion de movimiento: libera lo propio y deja el origen vacio
    Grilla& operator=(Grilla&& otro) noexcept {
        if (this != &otro) {
            delete[] datos_;
            ancho_ = otro.ancho_;
            alto_ = otro.alto_;
            datos_ = otro.datos_;
            otro.ancho_ = 0;
            otro.alto_ = 0;
            otro.datos_ = nullptr;
        }
        return *this;
    }

    T& at(int x, int y) {
        if (x < 0 || x >= ancho_ || y < 0 || y >= alto_) {
            throw std::out_of_range("Coordenadas fuera de la grilla");
        }
        return datos_[y * ancho_ + x];
    }

    const T& at(int x, int y) const {
        if (x < 0 || x >= ancho_ || y < 0 || y >= alto_) {
            throw std::out_of_range("Coordenadas fuera de la grilla");
        }
        return datos_[y * ancho_ + x];
    }

    int ancho() const { return ancho_; }
    int alto() const { return alto_; }
};