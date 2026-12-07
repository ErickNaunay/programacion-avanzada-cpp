#include <algorithm>
#include <atomic>
#include <exception>
#include <iostream>
#include <numeric>
#include <thread>
#include <vector>

#include "cola_de_comandos.h"
#include "juego.h"
#include "oleadas.h"
#include "terminal.h"

// RAII sobre la terminal: el constructor activa el modo crudo y el destructor
// lo restaura. Si una excepcion atraviesa el bloque donde vive, el destructor
// corre igual al deshacer la pila.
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

// Corre el juego hasta que el jugador presiona q. Devuelve cuanto tardo
// cada cuadro, en microsegundos, sin contar la pausa de 50 ms.
std::vector<long long> jugar(Juego& juego, ColaDeComandos& cola) {
    std::vector<long long> tiempos;
    while (!juego.quiereSalir()) {
        long long inicio = microsegundos();

        while (std::optional<char> tecla = cola.sacar()) {
            juego.aplicarTecla(*tecla);
        }
        if (juego.quiereSalir()) {
            break;
        }
        juego.avanzarCuadro();
        irAlInicio();
        std::cout << juego.dibujar() << std::flush;

        tiempos.push_back(microsegundos() - inicio);
        esperarMilisegundos(50);
    }
    return tiempos;
}

void imprimirResumen(const std::vector<long long>& tiempos, const Marcador& marcador) {
    std::cout << "Cuadros: " << tiempos.size() << "\n";
    if (!tiempos.empty()) {
        long long total = std::accumulate(tiempos.begin(), tiempos.end(), 0LL);
        long long peor = *std::max_element(tiempos.begin(), tiempos.end());
        long long lentos = std::count_if(tiempos.begin(), tiempos.end(),
            [](long long t) { return t > 16700; });
        std::cout << "Promedio por cuadro: " << total / static_cast<long long>(tiempos.size()) << " us\n";
        std::cout << "Peor cuadro: " << peor << " us\n";
        std::cout << "Cuadros sobre 16,7 ms: " << lentos << "\n";
    }
    std::optional<int> mejor = marcador.mejorPuntaje();
    if (mejor.has_value()) {
        std::cout << "Mejor puntaje: " << *mejor << "\n";
    } else {
        std::cout << "Mejor puntaje: ninguna partida terminada\n";
    }
}

int main() {
    try {
        Juego juego(oleadasDelJuego());  // valida las oleadas antes de jugar
        ColaDeComandos cola;
        std::atomic<bool> terminar{false};
        std::vector<long long> tiempos;

        {
            ModoTerminal modo;

            // Hilo del teclado: espera teclas de a poco para poder revisar
            // seguido si le pidieron terminar.
            std::thread teclado([&cola, &terminar]() {
                while (!terminar.load()) {
                    std::optional<char> tecla = leerTecla(20);
                    if (tecla.has_value()) {
                        cola.agregar(*tecla);
                    }
                }
            });

            try {
                tiempos = jugar(juego, cola);
            } catch (...) {
                // Aun con una excepcion, el hilo se avisa y se une antes de
                // seguir: un std::thread destruido sin join() llama a terminate.
                terminar = true;
                teclado.join();
                throw;
            }
            terminar = true;
            teclado.join();
        }  // aqui ModoTerminal restaura la terminal

        imprimirResumen(tiempos, juego.getMarcador());
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
}
