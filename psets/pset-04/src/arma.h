#pragma once

#include <stdexcept>
#include <optional>

class Arma {
private:
    int cadencia;
    std::optional<int> ultimoDisparo;

public:
    Arma(int cadencia = 5) : cadencia(5) {
        setCadencia(cadencia);
    }

    int getCadencia() const {
        return cadencia;
    }

    void setCadencia(int nuevaCadencia) {
        if (nuevaCadencia < 1) {
            throw std::invalid_argument(
                "cadencia no positiva");
        }

        cadencia = nuevaCadencia;
    }

    bool puedeDisparar(int cuadro) const {
        if (!ultimoDisparo.has_value()) {
            return true;
        }

        return cuadro - ultimoDisparo.value()
               >= cadencia;
    }

    bool disparar(int cuadro) {
        if (!puedeDisparar(cuadro)) {
            return false;
        }

        ultimoDisparo = cuadro;
        return true;
    }

    void reiniciar() {
        ultimoDisparo.reset();
    }
};