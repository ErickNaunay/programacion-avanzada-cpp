// Plantilla de tablero: usa new[]/delete[] y verifica los limites con at().
#pragma once

#include <stdexcept>

template <typename T>
class Grilla {
private:
    int ancho;
    int alto;
    T* celdas;

public:
    Grilla(int ancho, int alto) : ancho(ancho), alto(alto), celdas(nullptr) {
        if (ancho <= 0 || alto <= 0) {
            throw std::invalid_argument("dimensiones invalidas");
        }
        celdas = new T[ancho * alto]{};
    }

    ~Grilla() {
        delete[] celdas;
    }

    Grilla(const Grilla&) = delete;
    Grilla& operator=(const Grilla&) = delete;

    Grilla(Grilla&& otra) noexcept
        : ancho(otra.ancho), alto(otra.alto), celdas(otra.celdas) {
        otra.ancho = 0;
        otra.alto = 0;
        otra.celdas = nullptr;
    }

    Grilla& operator=(Grilla&& otra) noexcept {
        if (this != &otra) {
            delete[] celdas;
            ancho = otra.ancho;
            alto = otra.alto;
            celdas = otra.celdas;
            otra.ancho = 0;
            otra.alto = 0;
            otra.celdas = nullptr;
        }
        return *this;
    }

    int getAncho() const { return ancho; }
    int getAlto() const { return alto; }
    bool estaVacia() const { return celdas == nullptr; }

    T& at(int x, int y) {
        if (x < 0 || y < 0 || x >= ancho || y >= alto) {
            throw std::out_of_range("celda fuera de la grilla");
        }
        return celdas[y * ancho + x];
    }

    const T& at(int x, int y) const {
        if (x < 0 || y < 0 || x >= ancho || y >= alto) {
            throw std::out_of_range("celda fuera de la grilla");
        }
        return celdas[y * ancho + x];
    }
};
