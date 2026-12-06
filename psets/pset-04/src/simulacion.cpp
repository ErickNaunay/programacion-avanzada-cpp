#include <atomic>
#include <iostream>
#include <thread>

#include "cola_comandos.h"
#include "juego.h"
#include "oleadas.h"

int main() {
    Juego juego(crearOleadas());
    ColaDeComandos cola;
    std::atomic<int> enviadas(0);
    int procesadas = 0;

    std::thread guion([&cola, &enviadas]() {
        const char comandos[5] = {'a', 'd', ' ', 'd', 'r'};
        for (int i = 0; i < 5400; i++) {
            cola.agregar(comandos[i % 5]);
            enviadas++;
        }
    });

    for (int cuadro = 0; cuadro < 3000; cuadro++) {
        std::optional<char> tecla = cola.sacar();
        while (tecla.has_value()) {
            juego.aplicarTecla(*tecla);
            procesadas++;
            tecla = cola.sacar();
        }
        juego.avanzarCuadro();
    }

    guion.join();
    std::optional<char> tecla = cola.sacar();
    while (tecla.has_value()) {
        juego.aplicarTecla(*tecla);
        procesadas++;
        tecla = cola.sacar();
    }

    std::cout << "Teclas enviadas: " << enviadas << std::endl;
    std::cout << "Teclas procesadas: " << procesadas << std::endl;
    std::cout << "Partidas terminadas: " << juego.getPartidasTerminadas() << std::endl;
    std::cout << "Oleada actual: " << juego.getOleada() << std::endl;
    if (enviadas == procesadas) {
        std::cout << "Cuadra" << std::endl;
        return 0;
    }
    std::cout << "No cuadra" << std::endl;
    return 1;
}
