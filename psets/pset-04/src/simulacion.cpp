#include <atomic>
#include <iostream>
#include <string>
#include <thread>
#include <vector>

#include "cola_comandos.h"
#include "juego.h"

int main() {
    Juego juego(Juego::crearOleadasPorDefecto());
    ColaDeComandos cola;
    std::atomic<int> teclasEnviadas{0};

    // Guion fijo de 3000 teclas (movimientos, disparos y reinicios)
    std::vector<char> guion;
    guion.reserve(3000);
    const std::string patron = "aadd  a d  r";
    for (int i = 0; i < 3000; i++) {
        guion.push_back(patron[i % patron.size()]);
    }

    std::thread productor([&]() {
        for (char tecla : guion) {
            cola.agregar(tecla);
            teclasEnviadas.fetch_add(1, std::memory_order_relaxed);
        }
    });

    int teclasProcesadas = 0;
    for (int cuadro = 0; cuadro < 3000; cuadro++) {
        while (auto tecla = cola.sacar()) {
            juego.aplicarTecla(*tecla);
            teclasProcesadas++;
        }
        juego.avanzarCuadro();
    }

    productor.join();

    // Vaciar las teclas restantes que llegaron tras los 3000 cuadros
    while (auto tecla = cola.sacar()) {
        juego.aplicarTecla(*tecla);
        teclasProcesadas++;
    }

    int enviadas = teclasEnviadas.load(std::memory_order_relaxed);
    std::cout << "Teclas enviadas: " << enviadas << "\n";
    std::cout << "Teclas procesadas: " << teclasProcesadas << "\n";
    std::cout << "Partidas terminadas: " << juego.marcador().partidasTerminadas() << "\n";
    std::cout << "Oleada actual: " << juego.oleadaActual() << "\n";

    if (enviadas == teclasProcesadas) {
        std::cout << "Cuadra\n";
        return 0;
    } else {
        std::cout << "No cuadra\n";
        return 1;
    }
}