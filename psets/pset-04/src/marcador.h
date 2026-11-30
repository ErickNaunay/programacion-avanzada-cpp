#pragma once

#include <algorithm>
#include <optional>
#include <stdexcept>
#include <vector>

class Marcador {
public:
    Marcador() {
        puntos = 0;
    }

    void sumar(int cantidad) {//suuma cuando se mata a un enemigo
        if (cantidad < 0) {
            throw std::invalid_argument("no se pueden sumar puntos negativos");
        }
        puntos += cantidad;
    }

    int getPuntos() const { // partida de ahorita
        return puntos;
    }

    void terminarPartida() { // puntaje final
        puntajesFinales.push_back(puntos);
    }

    void reiniciar() { //para reiniciar
        puntos = 0;
    }

    int partidasTerminadas() const {// lista
        return puntajesFinales.size();
    }

    std::optional<int> mejorPuntaje() const {
        if (puntajesFinales.empty()) {  // no hay partidas terminadas: caja vacía
            return std::nullopt;
        }
        return *std::max_element(puntajesFinales.begin(), puntajesFinales.end());
    //busca elmayor de la lista
    }

private:
    int puntos;                        // los puntos de la partida que estás jugando
    std::vector<int> puntajesFinales;  // la lista de puntajes de las partidas que ya terminaron
};
