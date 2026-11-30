#pragma once

#include <optional>
#include <stdexcept>

class Arma {
public:
    Arma(int cadenciaInicial) {
        if (cadenciaInicial < 1) {
            throw std::invalid_argument("la cadencia no puede ser menor que 1");
        }
        cadencia = cadenciaInicial;
    }

    void setCadencia(int nuevaCadencia) { //cadencia no puede ser menor que uno
        if (nuevaCadencia < 1) {
            throw std::invalid_argument("la cadencia no puede ser menor que 1");
        }
        cadencia = nuevaCadencia;
    }

    int getCadencia() const {
        return cadencia;
    }

    bool puedeDisparar(int cuadro) const {//La caja está vacía o si ya pasaron 5 cuadros
        return !ultimoDisparo.has_value() || cuadro >= ultimoDisparo.value() + cadencia;
    //nunca dispare, pasaron 5 desde el ultimo disparo?
    }

    bool disparar(int cuadro) {
        if (!puedeDisparar(cuadro)) { // no recargo
            return false;
        }
        ultimoDisparo = cuadro; // sí recargó: anota este cuadro en la caja
        return true;
    }

    void reiniciar() { // al iniciar la partida
        ultimoDisparo.reset();
    }

private:
    int cadencia;  // cuánto hay que esperar: 5
    std::optional<int> ultimoDisparo; // cuándo fue el último disparo
};
