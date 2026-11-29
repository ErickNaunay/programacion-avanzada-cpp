#pragma once

#include <stdexcept>

template <typename T>
class Grilla {
public:
    Grilla(int anchoInicial, int altoInicial)
        : ancho(anchoInicial), alto(altoInicial), datos(nullptr) {
        if (ancho <= 0 || alto <= 0) {
            throw std::invalid_argument("dimensiones no positivas");
        }

        datos = new T[ancho * alto]{};
    }

    ~Grilla() {
        delete[] datos;
    }

    Grilla(const Grilla&) = delete;
    Grilla& operator=(const Grilla&) = delete;

    Grilla(Grilla&& otra) noexcept
        : ancho(otra.ancho), alto(otra.alto), datos(otra.datos) {
        otra.ancho = 0;
        otra.alto = 0;
        otra.datos = nullptr;
    }

    Grilla& operator=(Grilla&& otra) noexcept {
        if (this != &otra) {
            delete[] datos;

            ancho = otra.ancho;
            alto = otra.alto;
            datos = otra.datos;

            otra.ancho = 0;
            otra.alto = 0;
            otra.datos = nullptr;
        }

        return *this;
    }

    T& at(int x, int y) {
        verificar(x, y);
        return datos[y * ancho + x];
    }

    const T& at(int x, int y) const {
        verificar(x, y);
        return datos[y * ancho + x];
    }

    int getAncho() const {
        return ancho;
    }

    int getAlto() const {
        return alto;
    }

private:
    int ancho;
    int alto;
    T* datos;

    void verificar(int x, int y) const {
        if (x < 0 || x >= ancho || y < 0 || y >= alto) {
            throw std::out_of_range("fuera de la grilla");
        }
    }
};