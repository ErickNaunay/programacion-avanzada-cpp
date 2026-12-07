// Simula muchas teclas para probar los hilos sin usar la terminal.
#include "ColaDeComandos.h"
#include "Juego.h"

#include <atomic>
#include <iostream>
#include <optional>
#include <thread>

int main() {
    Juego juego;
    ColaDeComandos cola;
    std::atomic<int> enviadas(0);
    int procesadas = 0;

    std::thread guion([&cola, &enviadas]() {
        for (int i = 0; i < 5400; ++i) {
            char tecla = 'a';
            if (i % 151 == 0) tecla = 'r';
            else if (i % 5 == 0) tecla = ' ';
            else if (i % 2 == 0) tecla = 'd';
            cola.agregar(tecla);
            ++enviadas;
        }
    });

    // El hilo principal juega exactamente 3000 cuadros sin pausa.
    for (int cuadro = 0; cuadro < 3000; ++cuadro) {
        while (true) {
            std::optional<char> tecla = cola.sacar();
            if (!tecla.has_value()) break;
            juego.aplicarTecla(*tecla);
            ++procesadas;
        }
        juego.avanzarCuadro();
    }

    guion.join();
    while (true) {
        std::optional<char> tecla = cola.sacar();
        if (!tecla.has_value()) break;
        juego.aplicarTecla(*tecla);
        ++procesadas;
    }

    std::cout << "Teclas enviadas: " << enviadas.load() << '\n';
    std::cout << "Teclas procesadas: " << procesadas << '\n';
    std::cout << "Partidas terminadas: " << juego.getPartidasTerminadas() << '\n';
    std::cout << "Oleada actual: " << juego.getOleada() << '\n';

    bool cuadra = enviadas.load() == procesadas;
    std::cout << (cuadra ? "Cuadra" : "No cuadra") << '\n';
    return cuadra ? 0 : 1;
}
