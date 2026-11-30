#include <algorithm>
#include <atomic>
#include <cctype>
#include <iostream>
#include <numeric>
#include <thread>
#include <vector>

#include "cola_comandos.h"
#include "juego.h"
#include "terminal.h"

class ModoTerminal {
public:
    ModoTerminal() {
        activarModoCrudo();
        limpiarPantalla();
    }

    ~ModoTerminal() {
        restaurarTerminal();
    }

    ModoTerminal(const ModoTerminal&) = delete;
    ModoTerminal& operator=(const ModoTerminal&) = delete;
};

int main() {
    Juego juego(Juego::crearOleadasPorDefecto());
    ColaDeComandos cola;
    std::atomic<bool> ejecutando{true};
    std::vector<long long> tiemposCuadro;

    ModoTerminal terminal;

    std::thread hiloTeclado([&]() {
        while (ejecutando.load(std::memory_order_relaxed)) {
            if (auto tecla = leerTecla(20)) {
                char c = static_cast<char>(std::tolower(static_cast<unsigned char>(*tecla)));
                if (c == 'q') {
                    ejecutando.store(false, std::memory_order_relaxed);
                } else {
                    cola.agregar(*tecla);
                }
            }
        }
    });

    try {
        while (ejecutando.load(std::memory_order_relaxed)) {
            long long inicio = microsegundos();

            while (auto tecla = cola.sacar()) {
                juego.aplicarTecla(*tecla);
            }

            juego.avanzarCuadro();

            irAlInicio();
            std::cout << juego.renderizar() << std::flush;

            long long duracion = microsegundos() - inicio;
            tiemposCuadro.push_back(duracion);

            esperarMilisegundos(50);
        }
    } catch (...) {
        ejecutando.store(false, std::memory_order_relaxed);
        if (hiloTeclado.joinable()) {
            hiloTeclado.join();
        }
        throw;
    }

    ejecutando.store(false, std::memory_order_relaxed);
    if (hiloTeclado.joinable()) {
        hiloTeclado.join();
    }

    restaurarTerminal();

    long long totalCuadros = static_cast<long long>(tiemposCuadro.size());
    long long promedio = 0;
    long long peor = 0;
    long long sobreLimite = 0;

    if (!tiemposCuadro.empty()) {
        long long suma = std::accumulate(tiemposCuadro.begin(), tiemposCuadro.end(), 0LL);
        promedio = suma / totalCuadros;
        peor = *std::max_element(tiemposCuadro.begin(), tiemposCuadro.end());
        sobreLimite = std::count_if(tiemposCuadro.begin(), tiemposCuadro.end(),
            [](long long t) { return t > 16700; });
    }

    std::cout << "Cuadros: " << totalCuadros << "\n";
    std::cout << "Promedio por cuadro: " << promedio << " us\n";
    std::cout << "Peor cuadro: " << peor << " us\n";
    std::cout << "Cuadros sobre 16,7 ms: " << sobreLimite << "\n";

    if (auto mejor = juego.marcador().mejorPuntaje()) {
        std::cout << "Mejor puntaje: " << *mejor << "\n";
    } else {
        std::cout << "Mejor puntaje: ninguna partida terminada\n";
    }

    return 0;
}