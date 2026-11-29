#include <atomic>
#include <iostream>
#include <optional>
#include <thread>

#include "cola_comandos.h"
#include "juego.h"
#include "niveles_juego.h"

int main() {
    Juego juego(crearNivelesDelJuego());
    ColaDeComandos cola;

    std::atomic<int> enviadas = 0;
    int procesadas = 0;

    std::thread guion([&cola, &enviadas]() {
        for (int i = 0; i < 2400; i++) {
            char tecla;

            if (i % 500 == 0) {
                tecla = 'r';
            } else if (i % 5 == 0) {
                tecla = ' ';
            } else if (i % 2 == 0) {
                tecla = 'a';
            } else {
                tecla = 'd';
            }

            cola.agregar(tecla);
            enviadas++;
        }
    });

    for (int cuadro = 0; cuadro < 3000; cuadro++) {
        while (true) {
            std::optional<char> tecla = cola.sacar();

            if (!tecla.has_value()) {
                break;
            }

            juego.aplicarTecla(*tecla);
            procesadas++;
        }

        juego.avanzarCuadro();
    }

    guion.join();

    while (true) {
        std::optional<char> tecla = cola.sacar();

        if (!tecla.has_value()) {
            break;
        }

        juego.aplicarTecla(*tecla);
        procesadas++;
    }

    std::cout << "Teclas enviadas: " << enviadas << std::endl;
    std::cout << "Teclas procesadas: " << procesadas << std::endl;
    std::cout << "Partidas terminadas: " << juego.partidasTerminadas() << std::endl;
    std::cout << "Oleada actual: " << juego.getOleada() << std::endl;

    if (enviadas == procesadas) {
        std::cout << "Cuadra" << std::endl;
        return 0;
    }

    std::cout << "No cuadra" << std::endl;
    return 1;
}