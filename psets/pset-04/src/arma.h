#pragma once

#include <optional>
#include <stdexcept>

// La cadencia de disparo. Invariante: la cadencia nunca es menor que 1.
class Arma {
public:
    explicit Arma(int cadencia) {
        if (cadencia < 1) {
            throw std::invalid_argument("cadencia menor que 1");
        }
        this->cadencia = cadencia;
    }

    int getCadencia() const {
        return cadencia;
    }

    // Si la nueva cadencia es invalida lanza sin cambiar la actual.
    void setCadencia(int nueva) {
        if (nueva < 1) {
            throw std::invalid_argument("cadencia menor que 1");
        }
        cadencia = nueva;
    }

    // Intenta disparar en el cuadro dado. Devuelve true si se permite y lo
    // registra; false si todavia no pasa la cadencia desde el ultimo disparo.
    bool disparar(int cuadro) {
        if (ultimoDisparo.has_value() && cuadro < *ultimoDisparo + cadencia) {
            return false;
        }
        ultimoDisparo = cuadro;
        return true;
    }

private:
    int cadencia;
    std::optional<int> ultimoDisparo;  // vacio: nunca disparo
};
