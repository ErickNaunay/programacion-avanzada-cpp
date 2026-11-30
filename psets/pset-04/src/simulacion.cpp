// La misma logica del juego, sin terminal, para correrla con sanitizers.
// No incluye terminal.h.

#include <atomic>
#include <iostream>
#include <optional>
#include <string>
#include <thread>

#include "cola_de_comandos.h"
#include "juego.h"
#include "oleadas.h"

const int TECLAS_DEL_GUION = 5400;
const int CUADROS_A_JUGAR = 3000;

// El guion fijo: se mueve, dispara y cada tanto pide una partida nueva.
char teclaDelGuion(int numero) {
    const std::string patron = "ddd   aaa   r";
    return patron[numero % patron.size()];
}

int main() {
    Juego juego(oleadasDelJuego());
    ColaDeComandos cola;
    std::atomic<int> teclasEnviadas(0);
    int teclasProcesadas = 0;

    std::thread guion([&cola, &teclasEnviadas]() {
        for (int i = 0; i < TECLAS_DEL_GUION; i++) {
            cola.agregar(teclaDelGuion(i));
            teclasEnviadas++;
        }
    });

    for (int cuadro = 0; cuadro < CUADROS_A_JUGAR; cuadro++) {
        while (std::optional<char> tecla = cola.sacar()) {
            juego.aplicarTecla(tecla.value());
            teclasProcesadas++;
        }
        juego.avanzarCuadro();
    }

    guion.join();

    while (std::optional<char> tecla = cola.sacar()) {
        juego.aplicarTecla(tecla.value());
        teclasProcesadas++;
    }

    std::cout << "Teclas enviadas: " << teclasEnviadas << "\n";
    std::cout << "Teclas procesadas: " << teclasProcesadas << "\n";
    std::cout << "Partidas terminadas: " << juego.getMarcador().partidasTerminadas() << "\n";
    std::cout << "Oleada actual: " << juego.getOleada() << "\n";

    if (teclasEnviadas == teclasProcesadas) {
        std::cout << "Cuadra\n";
        return 0;
    }
    std::cout << "No cuadra\n";
    return 1;
}
