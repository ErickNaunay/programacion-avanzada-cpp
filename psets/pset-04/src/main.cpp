#include <algorithm>
#include <atomic>
#include <iostream>
#include <numeric>
#include <string>
#include <thread>
#include <utility>
#include <vector>
#include "terminal.h"
#include "cola_comandos.h"
#include "juego.h"

class ModoTerminal {
public:
    ModoTerminal() {
        activarModoCrudo();
    }

    ModoTerminal(const ModoTerminal&) = delete;
    ModoTerminal& operator=(const ModoTerminal&) = delete;

    ~ModoTerminal() {
        restaurarTerminal();
    }
};

std::string crearFila(
    const std::vector<std::pair<int, char>>& elementos
) {
    std::string fila(60, ' ');

    for (const auto& elemento : elementos) {
        if (elemento.first >= 0 && elemento.first < 60) {
            fila[static_cast<std::size_t>(elemento.first)] =
                elemento.second;
        }
    }

    return fila;
}

std::vector<std::vector<std::string>> crearNiveles() {
    std::vector<std::vector<std::string>> niveles(3);

    niveles[0] = {
        crearFila({}),
        crearFila({
            {5, 'W'}, {15, 'M'}, {25, 'W'}, {35, 'M'}
        }),
        crearFila({}),
        crearFila({{25, 'N'}}),
        crearFila({}),
        crearFila({
            {10, '#'}, {11, '#'}, {12, '#'},
            {13, '#'}, {14, '#'}, {15, '#'},
            {40, '#'}, {41, '#'}, {42, '#'},
            {43, '#'}, {44, '#'}, {45, '#'}
        })
    };

    niveles[1] = {
        crearFila({}),
        crearFila({
            {3, 'W'}, {12, 'M'}, {21, 'W'},
            {30, 'M'}, {39, 'W'}, {48, 'M'}
        }),
        crearFila({}),
        crearFila({{30, 'N'}}),
        crearFila({}),
        crearFila({
            {5, '#'}, {6, '#'}, {7, '#'},
            {25, '#'}, {26, '#'}, {27, '#'},
            {45, '#'}, {46, '#'}, {47, '#'}
        })
    };

    niveles[2] = {
        crearFila({}),
        crearFila({
            {3, 'W'}, {9, 'M'}, {15, 'N'},
            {21, 'M'}, {27, 'W'}, {33, 'M'},
            {39, 'N'}, {45, 'M'}, {51, 'W'}
        }),
        crearFila({}),
        crearFila({{30, 'N'}}),
        crearFila({}),
        crearFila({
            {3, '#'}, {4, '#'}, {5, '#'},
            {20, '#'}, {21, '#'}, {22, '#'},
            {37, '#'}, {38, '#'}, {39, '#'},
            {54, '#'}, {55, '#'}, {56, '#'}
        })
    };

    return niveles;
}

int main() {
    try {
        Juego juego(crearNiveles());
        ColaDeComandos cola;

        std::atomic<bool> detenerTeclado{false};

        std::vector<long long> tiemposCuadro;

        {
            ModoTerminal modo;

            std::thread hiloTeclado([&]() {
                while (!detenerTeclado.load()) {
                    std::optional<char> tecla = leerTecla(10);

                    if (tecla.has_value()) {
                        cola.agregar(*tecla);
                    }
                }
            });

            try {
                limpiarPantalla();

                bool salir = false;

                while (!salir) {
                    long long inicio = microsegundos();

                    // Procesar todas las teclas pendientes.
                    while (true) {
                        std::optional<char> tecla = cola.sacar();

                        if (!tecla.has_value()) {
                            break;
                        }

                        if (*tecla == 'q' || *tecla == 'Q') {
                            salir = true;
                            break;
                        }

                        juego.procesarComando(*tecla);
                    }

                    if (salir) {
                        break;
                    }

                    juego.avanzarCuadro();

                    irAlInicio();
                    std::cout << juego.renderizar() << std::flush;

                    long long fin = microsegundos();

                    tiemposCuadro.push_back(fin - inicio);

                    esperarMilisegundos(50);
                }

            } catch (...) {
                detenerTeclado.store(true);

                if (hiloTeclado.joinable()) {
                    hiloTeclado.join();
                }

                throw;
            }

            detenerTeclado.store(true);

            if (hiloTeclado.joinable()) {
                hiloTeclado.join();
            }
        }

        long long promedio = 0;
        long long peorCuadro = 0;
        int cuadrosLentos = 0;

        if (!tiemposCuadro.empty()) {
            long long suma = std::accumulate(
                tiemposCuadro.begin(),
                tiemposCuadro.end(),
                0LL
            );

            promedio = suma /
                static_cast<long long>(tiemposCuadro.size());

            peorCuadro = *std::max_element(
                tiemposCuadro.begin(),
                tiemposCuadro.end()
            );

            cuadrosLentos = static_cast<int>(
                std::count_if(
                    tiemposCuadro.begin(),
                    tiemposCuadro.end(),
                    [](long long tiempo) {
                        return tiempo > 16700;
                    }
                )
            );
        }

        std::cout << "\nCuadros: " << tiemposCuadro.size() << '\n';
        std::cout << "Promedio por cuadro: "
                  << promedio << " us\n";
        std::cout << "Peor cuadro: "
                  << peorCuadro << " us\n";
        std::cout << "Cuadros sobre 16,7 ms: "
                  << cuadrosLentos << '\n';

        std::optional<int> mejor = juego.mejorPuntaje();

        if (mejor.has_value()) {
            std::cout << "Mejor puntaje: " << *mejor << '\n';
        } else {
            std::cout << "Mejor puntaje: ninguna partida terminada\n";
        }

        return 0;

    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
}
