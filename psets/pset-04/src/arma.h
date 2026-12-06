#pragma once

#include <stdexcept>

class Arma {
public:
    explicit Arma(int nuevaCadencia = 5)
        : cadencia(5), ultimoDisparo(-1000000) {
        setCadencia(nuevaCadencia);
    }

    void setCadencia(int nuevaCadencia) {
        if (nuevaCadencia < 1) {
            throw std::invalid_argument("cadencia invalida");
        }
        cadencia = nuevaCadencia;
    }

    int getCadencia() const {
        return cadencia;
    }

    bool puedeDisparar(int cuadro) const {
        return cuadro >= ultimoDisparo + cadencia;
    }

    void registrarDisparo(int cuadro) {
        ultimoDisparo = cuadro;
    }

private:
    int cadencia;
    int ultimoDisparo;
};
