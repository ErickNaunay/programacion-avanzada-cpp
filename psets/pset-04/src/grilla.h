// src/grilla.h
#pragma once

#include <stdexcept>
#include <utility>

template <typename T>
class Grilla {
public:
    Grilla(int ancho, int alto) {
        if (ancho <= 0 || alto <= 0) {
            throw std::invalid_argument("dimensiones invalidas");
        }
        this->ancho = ancho;
        this->alto = alto;
        datos = new T[ancho * alto]();
    }

    ~Grilla() {
        delete[] datos;
    }

    // No se copia.
    Grilla(const Grilla&) = delete;
    Grilla& operator=(const Grilla&) = delete;

    // Se mueve.
    Grilla(Grilla&& otra) noexcept {
        ancho = otra.ancho;
        alto = otra.alto;
        datos = otra.datos;
        otra.datos = nullptr;
        otra.ancho = 0;
        otra.alto = 0;
    }

    Grilla& operator=(Grilla&& otra) noexcept {
        if (this != &otra) {
            delete[] datos;
            ancho = otra.ancho;
            alto = otra.alto;
            datos = otra.datos;
            otra.datos = nullptr;
            otra.ancho = 0;
            otra.alto = 0;
        }
        return *this;
    }

    T& at(int x, int y) {
        if (x < 0 || x >= ancho || y < 0 || y >= alto) {
            throw std::out_of_range("fuera de la grilla");
        }
        return datos[y * ancho + x];
    }

    const T& at(int x, int y) const {
        if (x < 0 || x >= ancho || y < 0 || y >= alto) {
            throw std::out_of_range("fuera de la grilla");
        }
        return datos[y * ancho + x];
    }

    int getAncho() const { return ancho; }
    int getAlto() const { return alto; }

private:
    int ancho;
    int alto;
    T* datos;
};