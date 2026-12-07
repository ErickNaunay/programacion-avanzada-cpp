// Ejecuta el juego real en terminal y recibe las teclas del jugador.
#include "ColaDeComandos.h"
#include "Juego.h"
#include "terminal.h"

#include <algorithm>
#include <atomic>
#include <exception>
#include <iostream>
#include <numeric>
#include <thread>
#include <vector>

class ModoTerminal {
public:
    ModoTerminal() { activarModoCrudo(); }
    ~ModoTerminal() { restaurarTerminal(); }

    ModoTerminal(const ModoTerminal&) = delete;
    ModoTerminal& operator=(const ModoTerminal&) = delete;
};

int main() {
    std::vector<long long> duraciones;

    try {
        Juego juego;
        ColaDeComandos cola;
        std::atomic<bool> terminarTeclado(false);

        {
            ModoTerminal terminal;
            limpiarPantalla();

            std::thread teclado([&cola, &terminarTeclado]() {
                while (!terminarTeclado.load()) {
                    std::optional<char> tecla = leerTecla(10);
                    if (tecla.has_value()) cola.agregar(*tecla);
                }
            });

            try {
                while (!juego.quiereSalir()) {
                    long long inicio = microsegundos();

                    while (true) {
                        std::optional<char> tecla = cola.sacar();
                        if (!tecla.has_value()) break;
                        juego.aplicarTecla(*tecla);
                        if (juego.quiereSalir()) break;
                    }

                    if (juego.quiereSalir()) break;
                    juego.avanzarCuadro();
                    irAlInicio();
                    std::cout << juego.dibujar() << std::flush;
                    duraciones.push_back(microsegundos() - inicio);

                    esperarMilisegundos(50);
                }
            } catch (...) {
                terminarTeclado.store(true);
                teclado.join();
                throw;
            }

            terminarTeclado.store(true);
            teclado.join();
        }

        long long suma = std::accumulate(duraciones.begin(), duraciones.end(), 0LL);
        long long peor = duraciones.empty() ? 0 :
            *std::max_element(duraciones.begin(), duraciones.end());
        int lentos = static_cast<int>(std::count_if(
            duraciones.begin(), duraciones.end(),
            [](long long tiempo) { return tiempo > 16700; }));

        std::cout << "Cuadros: " << duraciones.size() << '\n';
        std::cout << "Promedio por cuadro: "
                  << (duraciones.empty() ? 0 : suma / static_cast<long long>(duraciones.size()))
                  << " us\n";
        std::cout << "Peor cuadro: " << peor << " us\n";
        std::cout << "Cuadros sobre 16,7 ms: " << lentos << '\n';

        std::optional<int> mejor = juego.getMarcador().mejorPuntaje();
        if (mejor.has_value()) {
            std::cout << "Mejor puntaje: " << *mejor << '\n';
        } else {
            std::cout << "Mejor puntaje: ninguna partida terminada\n";
        }
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
