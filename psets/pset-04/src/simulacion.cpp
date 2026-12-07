// La misma logica del juego, sin terminal, para correrla con sanitizers.
#include <atomic>
#include <exception>
#include <iostream>
#include <thread>
#include <vector>

#include "cola_de_comandos.h"
#include "juego.h"
#include "oleadas.h"

// Un guion fijo de 5400 teclas: 200 vueltas de un patron de 27 teclas con
// movimientos, disparos, una tecla que se ignora y una r.
std::vector<char> armarGuion() {
    const std::vector<char> patron = {
        'a', ' ', 'a', ' ', 'a', ' ', 'x', ' ', ' ',
        'd', ' ', 'd', ' ', 'd', ' ', 'D', ' ', 'A',
        ' ', 'd', 'd', ' ', 'a', 'a', ' ', 'r', ' ',
    };
    std::vector<char> guion;
    for (int vuelta = 0; vuelta < 200; vuelta++) {
        guion.insert(guion.end(), patron.begin(), patron.end());
    }
    return guion;
}

int main() {
    try {
        Juego juego(oleadasDelJuego());
        ColaDeComandos cola;
        std::atomic<int> enviadas{0};
        int procesadas = 0;
        const std::vector<char> guion = armarGuion();

        std::thread productor([&cola, &enviadas, &guion]() {
            for (char tecla : guion) {
                cola.agregar(tecla);
                enviadas++;
                std::this_thread::yield();
            }
        });

        for (int i = 0; i < 3000; i++) {
            while (std::optional<char> tecla = cola.sacar()) {
                juego.aplicarTecla(*tecla);
                procesadas++;
            }
            juego.avanzarCuadro();
        }

        productor.join();
        while (std::optional<char> tecla = cola.sacar()) {
            juego.aplicarTecla(*tecla);
            procesadas++;
        }

        bool cuadra = enviadas.load() == procesadas;
        std::cout << "Teclas enviadas: " << enviadas.load() << "\n";
        std::cout << "Teclas procesadas: " << procesadas << "\n";
        std::cout << "Partidas terminadas: " << juego.getMarcador().partidasTerminadas() << "\n";
        std::cout << "Oleada actual: " << juego.getOleada() << "\n";
        std::cout << (cuadra ? "Cuadra" : "No cuadra") << "\n";
        return cuadra ? 0 : 1;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
}
