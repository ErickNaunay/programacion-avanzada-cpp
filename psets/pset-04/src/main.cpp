#include "terminal.h"
#include <algorithm>
#include <atomic>
#include <iostream>
#include <numeric>
#include <thread>
#include <vector>

#include "cola_comandos.h"
#include "juego.h"
#include "niveles_por_defecto.h"
#include "terminal.h"

class ModoTerminal {
public:
    ModoTerminal() {
        activarModoCrudo();
    }

    ~ModoTerminal() {
        restaurarTerminal();
    }
};

void dibujarJuego(const Juego& juego) {
    irAlInicio();
    std::cout << "Puntos: " << juego.getPuntaje()
              << "  Vidas: " << juego.getVidas()
              << "  Oleada: " << juego.getOleadaActual() << "\n";

    Grilla<char> pantalla = juego.dibujar();
    for (int y = 0; y < Juego::ALTO; y++) {
        for (int x = 0; x < Juego::ANCHO; x++) {
            std::cout << pantalla.at(x, y);
        }
        std::cout << '\n';
    }

    if (juego.termino()) {
        std::cout << (juego.gano() ? "Ganaste. r: reiniciar, q: salir" : "Perdiste. r: reiniciar, q: salir");
    } else {
        std::cout << "a/d: mover  espacio: disparar  q: salir";
    }
    std::cout << std::flush;
}

int main() {
    ColaDeComandos cola;
    std::atomic<bool> terminarTeclado(false);
    std::vector<long long> tiempos;
    Juego juego(crearNivelesPorDefecto());

    try {
        ModoTerminal modo;
        limpiarPantalla();

        std::thread teclado([&cola, &terminarTeclado]() {
            while (!terminarTeclado.load()) {
                std::optional<char> tecla = leerTecla(10);
                if (tecla) {
                    cola.agregar(*tecla);
                }
            }
        });

        try {
            while (!juego.debeSalir()) {
                long long inicio = microsegundos();

                std::optional<char> tecla = cola.sacar();
                while (tecla) {
                    juego.aplicarTecla(*tecla);
                    tecla = cola.sacar();
                }

                juego.avanzarCuadro();
                dibujarJuego(juego);

                long long duracion = microsegundos() - inicio;
                tiempos.push_back(duracion);
                esperarMilisegundos(50);
            }
        } catch (...) {
            terminarTeclado = true;
            teclado.join();
            throw;
        }

        terminarTeclado = true;
        teclado.join();
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    long long total = std::accumulate(tiempos.begin(), tiempos.end(), 0LL);
    long long peor = tiempos.empty() ? 0 : *std::max_element(tiempos.begin(), tiempos.end());
    int lentos = static_cast<int>(std::count_if(tiempos.begin(), tiempos.end(),
        [](long long tiempo) {
            return tiempo > 16700;
        }));

    std::cout << "Cuadros: " << tiempos.size() << std::endl;
    if (!tiempos.empty()) {
        std::cout << "Promedio por cuadro: " << total / static_cast<long long>(tiempos.size()) << " us" << std::endl;
        std::cout << "Peor cuadro: " << peor << " us" << std::endl;
    } else {
        std::cout << "Promedio por cuadro: 0 us" << std::endl;
        std::cout << "Peor cuadro: 0 us" << std::endl;
    }
    std::cout << "Cuadros sobre 16,7 ms: " << lentos << std::endl;

    std::optional<int> mejor = juego.mejorPuntaje();
    if (mejor) {
        std::cout << "Mejor puntaje: " << *mejor << std::endl;
    } else {
        std::cout << "Mejor puntaje: ninguna partida terminada" << std::endl;
    }

    return 0;
}
