#pragma once

#include <stdexcept>

template <typename T>
class Grilla {
private:
    int ancho;
    int alto;
    T* celdas;
public:
    Grilla(int nuevoAncho, int nuevoAlto) {
        if (nuevoAncho <= 0 || nuevoAlto <= 0) {
            throw std::invalid_argument("dimensiones no positivas");
        }
        ancho = nuevoAncho;
        alto = nuevoAlto;
        celdas = new T[ancho * alto]();
    }

    ~Grilla() {
        delete[] celdas;
    }

    Grilla(const Grilla<T>& otra) = delete;
    Grilla<T>& operator=(const Grilla<T>& otra) = delete;

    Grilla(Grilla<T>&& otra) noexcept {
        ancho = otra.ancho;
        alto = otra.alto;
        celdas = otra.celdas;
        otra.ancho = 0;
        otra.alto = 0;
        otra.celdas = nullptr;
    }

    Grilla<T>& operator=(Grilla<T>&& otra) noexcept {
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

    T& at(int x, int y) {
        if (x < 0 || x >= ancho || y < 0 || y >= alto) {
            throw std::out_of_range("posicion fuera de la grilla");
        }
        return celdas[y * ancho + x];
    }

    int getAncho() {
        return ancho;
    }

    int getAlto() {
        return alto;
    }

    bool vacia() {
        return celdas == nullptr;
    }
};
