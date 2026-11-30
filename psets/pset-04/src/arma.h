#pragma once

#include <stdexcept>

class Arma {
private:
    int cadencia_;
    int ultimoDisparo_;
    bool haDisparado_;

public:
    explicit Arma(int cadencia = 5)
        : cadencia_(5), ultimoDisparo_(0), haDisparado_(false) {
        setCadencia(cadencia);
    }

    void setCadencia(int nuevaCadencia) {
        if (nuevaCadencia < 1) {
            throw std::invalid_argument("La cadencia no puede ser menor que 1");
        }
        cadencia_ = nuevaCadencia;
    }

    int cadencia() const {
        return cadencia_;
    }

    bool puedeDisparar(int cuadro) const {
        if (!haDisparado_) {
            return true;
        }
        return cuadro >= ultimoDisparo_ + cadencia_;
    }

    bool intentarDisparar(int cuadro) {
        if (!puedeDisparar(cuadro)) {
            return false;
        }
        ultimoDisparo_ = cuadro;
        haDisparado_ = true;
        return true;
    }

    void reiniciar() {
        ultimoDisparo_ = 0;
        haDisparado_ = false;
    }
};