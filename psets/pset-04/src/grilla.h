
#pragma once

#include <stdexcept>
#include <utility>

template <typename T>
class Grilla {
private:
    int ancho;
    int alto;
    T* datos;

public:
    // Constructor
    Grilla(int ancho, int alto)
        : ancho(ancho), alto(alto), datos(nullptr) {

        if (ancho <= 0 || alto <= 0) {
            throw std::invalid_argument(
                "Las dimensiones deben ser positivas"
            );
        }

        datos = new T[ancho * alto]{};
    }

    // Destructor
    ~Grilla() {
        delete[] datos;
    }

    // No permitimos copiar la grilla.
    Grilla(const Grilla&) = delete;
    Grilla& operator=(const Grilla&) = delete;

    // Constructor de movimiento
    Grilla(Grilla&& otra) noexcept
        : ancho(otra.ancho),
          alto(otra.alto),
          datos(otra.datos) {

        otra.ancho = 0;
        otra.alto = 0;
        otra.datos = nullptr;
    }

    // Asignacion de movimiento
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

    // Acceso a una celda
    T& at(int x, int y) {
        if (x < 0 || y < 0 || x >= ancho || y >= alto) {
            throw std::out_of_range("Posicion fuera de la grilla");
        }

        return datos[y * ancho + x];
    }

    // Acceso de solo lectura
    const T& at(int x, int y) const {
        if (x < 0 || y < 0 || x >= ancho || y >= alto) {
            throw std::out_of_range("Posicion fuera de la grilla");
        }

        return datos[y * ancho + x];
    }

    int getAncho() const {
        return ancho;
    }

    int getAlto() const {
        return alto;
    }
};
