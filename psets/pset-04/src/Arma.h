// Controla la cadencia: la nave solo puede disparar cada 5 cuadros.
#pragma once

#include <optional>
#include <stdexcept>

class Arma {
private:
    int cadencia;
    std::optional<int> ultimoDisparo;

public:
    explicit Arma(int cadencia = 5) : cadencia(5), ultimoDisparo(std::nullopt) {
        setCadencia(cadencia);
    }

    void setCadencia(int nuevaCadencia) {
        if (nuevaCadencia < 1) {
            throw std::invalid_argument("cadencia invalida");
        }
        cadencia = nuevaCadencia;
    }

    int getCadencia() const { return cadencia; }

    bool disparar(int cuadro) {
        if (ultimoDisparo.has_value() && cuadro < *ultimoDisparo + cadencia) {
            return false;
        }
        ultimoDisparo = cuadro;
        return true;
    }
};
