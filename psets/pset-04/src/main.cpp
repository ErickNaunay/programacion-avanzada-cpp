#include <algorithm>
#include <atomic>
#include <iostream>
#include <numeric>
#include <optional>
#include <thread>
#include <vector>

#include "cola_comandos.h"
#include "juego.h"
#include "oleadas.h"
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

void dibujarJuego(Juego& juego) {
    irAlInicio();
    std::cout << "Puntos: " << juego.getPuntos() << "  Vidas: " << juego.getVidas()
              << "  Oleada: " << juego.getOleada() << "                    \n";
    std::vector<std::string> lineas = juego.dibujar();
    for (const std::string& linea : lineas) {
        std::cout << linea << '\n';
    }
    if (juego.haTerminado()) {
        std::cout << (juego.haGanado() ? "Ganaste" : "Perdiste") << " | r: reiniciar  q: salir             \n";
    } else {
        std::cout << "a/d: mover  espacio: disparar  q: salir             \n";
    }
    std::cout << std::flush;
}

int main() {
    std::vector<long long> tiempos;
    std::optional<int> mejor;
    try {
        Juego juego(crearOleadas());
        ColaDeComandos cola;
        std::atomic<bool> activo(true);
        {
            ModoTerminal terminal;
            limpiarPantalla();
            std::thread teclado([&cola, &activo]() {
                while (activo) {
                    std::optional<char> tecla = leerTecla(20);
                    if (tecla.has_value()) {
                        cola.agregar(*tecla);
                    }
                }
            });
            try {
                while (!juego.quiereSalir()) {
                    long long inicio = microsegundos();
                    std::optional<char> tecla = cola.sacar();
                    while (tecla.has_value()) {
                        juego.aplicarTecla(*tecla);
                        tecla = cola.sacar();
                    }
                    juego.avanzarCuadro();
                    dibujarJuego(juego);
                    tiempos.push_back(microsegundos() - inicio);
                    esperarMilisegundos(50);
                }
            } catch (...) {
                activo = false;
                teclado.join();
                throw;
            }
            activo = false;
            teclado.join();
            mejor = juego.mejorPuntaje();
        }
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    long long total = std::accumulate(tiempos.begin(), tiempos.end(), 0LL);
    long long peor = tiempos.empty() ? 0 : *std::max_element(tiempos.begin(), tiempos.end());
    int lentos = std::count_if(tiempos.begin(), tiempos.end(), [](long long tiempo) {
        return tiempo > 16700;
    });
    std::cout << "Cuadros: " << tiempos.size() << std::endl;
    std::cout << "Promedio por cuadro: " << (tiempos.empty() ? 0 : total / static_cast<long long>(tiempos.size())) << " us\n";
    std::cout << "Peor cuadro: " << peor << " us\n";
    std::cout << "Cuadros sobre 16,7 ms: " << lentos << std::endl;
    if (mejor.has_value()) {
        std::cout << "Mejor puntaje: " << *mejor << std::endl;
    } else {
        std::cout << "Mejor puntaje: ninguna partida terminada" << std::endl;
    }
    return 0;
}
