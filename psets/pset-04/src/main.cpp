#include <algorithm>
#include <atomic>
#include <iostream>
#include <numeric>
#include <optional>
#include <thread>
#include <vector>

#include "cola_comandos.h"
#include "juego.h"
#include "niveles_juego.h"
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
    Grilla<char> pantalla = juego.crearPantalla();

    std::cout << "Puntos: " << juego.getPuntos()
              << "  Vidas: " << juego.getVidas()
              << "  Oleada: " << juego.getOleada()
              << "\n";

    for (int y = 0; y < 20; y++) {
        for (int x = 0; x < 60; x++) {
            std::cout << pantalla.at(x, y);
        }

        std::cout << '\n';
    }

    if (juego.estaTerminada()) {
        if (juego.ganoPartida()) {
            std::cout << "GANASTE. r: reiniciar  q: salir";
        } else {
            std::cout << "PERDISTE. r: reiniciar  q: salir";
        }
    } else {
        std::cout << "a/d: mover  espacio: disparar  q: salir";
    }

    std::cout << std::flush;
}

int main() {
    std::vector<long long> tiempos;
    std::optional<int> mejorPuntaje;

    try {
        ColaDeComandos cola;
        std::atomic<bool> terminarTeclado = false;
        std::thread teclado;

        {
            ModoTerminal modoTerminal;
            Juego juego(crearNivelesDelJuego());

            teclado = std::thread([&cola, &terminarTeclado]() {
                while (!terminarTeclado.load()) {
                    std::optional<char> tecla = leerTecla(10);

                    if (tecla.has_value()) {
                        cola.agregar(*tecla);
                    }
                }
            });

            limpiarPantalla();

            try {
                while (!juego.quiereSalir()) {
                    long long inicio = microsegundos();

                    while (true) {
                        std::optional<char> tecla = cola.sacar();

                        if (!tecla.has_value()) {
                            break;
                        }

                        juego.aplicarTecla(*tecla);
                    }

                    if (juego.quiereSalir()) {
                        break;
                    }

                    bool avanzo = !juego.estaTerminada();

                    if (avanzo) {
                        juego.avanzarCuadro();
                    }

                    irAlInicio();
                    dibujarJuego(juego);

                    if (avanzo) {
                        tiempos.push_back(microsegundos() - inicio);
                    }

                    esperarMilisegundos(50);
                }

                mejorPuntaje = juego.mejorPuntaje();
            } catch (...) {
                terminarTeclado = true;

                if (teclado.joinable()) {
                    teclado.join();
                }

                throw;
            }

            terminarTeclado = true;

            if (teclado.joinable()) {
                teclado.join();
            }
        }

    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << std::endl;
        return 1;
    }

    long long promedio = 0;
    long long peor = 0;
    int lentos = 0;

    if (!tiempos.empty()) {
        long long total =
            std::accumulate(tiempos.begin(), tiempos.end(), 0LL);

        promedio = total / static_cast<long long>(tiempos.size());

        peor = *std::max_element(tiempos.begin(), tiempos.end());

        lentos = static_cast<int>(
            std::count_if(
                tiempos.begin(),
                tiempos.end(),
                [](long long tiempo) {
                    return tiempo > 16700;
                }
            )
        );
    }

    std::cout << "Cuadros: " << tiempos.size() << std::endl;
    std::cout << "Promedio por cuadro: " << promedio << " us" << std::endl;
    std::cout << "Peor cuadro: " << peor << " us" << std::endl;
    std::cout << "Cuadros sobre 16,7 ms: " << lentos << std::endl;

    if (mejorPuntaje.has_value()) {
        std::cout << "Mejor puntaje: " << *mejorPuntaje << std::endl;
    } else {
        std::cout << "Mejor puntaje: ninguna partida terminada" << std::endl;
    }

    return 0;
}