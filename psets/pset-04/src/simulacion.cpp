#include <atomic>
#include <iostream>
#include <thread>

#include "cola_comandos.h"
#include "juego.h"
#include "niveles_por_defecto.h"

int main() {
    Juego juego(crearNivelesPorDefecto());
    ColaDeComandos cola;
    std::atomic<int> enviadas(0);
    int procesadas = 0;

    std::thread guion([&cola, &enviadas]() {
        for (int i = 0; i < 5400; i++) {
            char tecla;
            if (i % 17 == 0) tecla = ' ';
            else if (i % 4 == 0) tecla = 'a';
            else if (i % 4 == 1) tecla = 'd';
            else if (i % 700 == 0) tecla = 'r';
            else tecla = 'x';
            cola.agregar(tecla);
            enviadas++;
        }
    });

    for (int cuadro = 0; cuadro < 3000; cuadro++) {
        std::optional<char> tecla = cola.sacar();
        while (tecla) {
            juego.aplicarTecla(*tecla);
            procesadas++;
            tecla = cola.sacar();
        }
        juego.avanzarCuadro();
    }

    guion.join();

    std::optional<char> tecla = cola.sacar();
    while (tecla) {
        juego.aplicarTecla(*tecla);
        procesadas++;
        tecla = cola.sacar();
    }

    std::cout << "Teclas enviadas: " << enviadas.load() << std::endl;
    std::cout << "Teclas procesadas: " << procesadas << std::endl;
    std::cout << "Partidas terminadas: " << juego.partidasTerminadas() << std::endl;
    std::cout << "Oleada actual: " << juego.getOleadaActual() << std::endl;

    if (enviadas.load() == procesadas) {
        std::cout << "Cuadra" << std::endl;
        return 0;
    }

    std::cout << "No cuadra" << std::endl;
    return 1;
}
