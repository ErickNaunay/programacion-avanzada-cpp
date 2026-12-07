#include "terminal.h"
#include "juego.h"
#include "cola_de_comandos.h"

#include <iostream>
#include <thread>
#include <atomic>
#include <vector>
#include <algorithm>
#include <numeric>
#include <stdexcept>
#include <string>
#include <exception>

class ModoTerminal {
public:
    ModoTerminal() {
        activarModoCrudo();
    }

    ~ModoTerminal() {
        restaurarTerminal();
    }

    ModoTerminal(const ModoTerminal&) = delete;

    ModoTerminal& operator=(
        const ModoTerminal&) = delete;
};

void imprimirJuego(const Juego& juego,
                   Grilla<char>& pantalla) {

    juego.dibujar(pantalla);

    irAlInicio();

    std::cout
        << "INVASORES"
        << " | Puntos: "
        << juego.getMarcador().getPuntos()
        << " | Vidas: "
        << juego.getNave().getVidas()
        << " | Oleada: "
        << juego.getOleadaActual()
        << "/"
        << juego.getCantidadOleadas()
        << "        \n";

    std::cout
        << "+"
        << std::string(Nivel::ANCHO, '-')
        << "+\n";

    for (int y = 0; y < Nivel::ALTO; y++) {

        std::cout << "|";

        for (int x = 0; x < Nivel::ANCHO; x++) {
            std::cout << pantalla.at(x, y);
        }

        std::cout << "|\n";
    }

    std::cout
        << "+"
        << std::string(Nivel::ANCHO, '-')
        << "+\n";

    std::string mensaje;

    switch (juego.getEstado()) {

        case EstadoJuego::EnCurso:
            mensaje =
                "A/D: mover | ESPACIO: disparar | Q: salir";
            break;

        case EstadoJuego::Ganado:
            mensaje =
                "GANASTE! R: nueva partida | Q: salir";
            break;

        case EstadoJuego::Perdido:
            mensaje =
                "PERDISTE! R: nueva partida | Q: salir";
            break;
    }

    std::cout
        << mensaje
        << std::string(70 - mensaje.size(), ' ')
        << '\n'
        << std::flush;
}

void imprimirResumen(
    const Juego& juego,
    const std::vector<long long>& tiempos) {

    double promedio = 0;
    long long peor = 0;

    if (!tiempos.empty()) {

        promedio = static_cast<double>(
            std::accumulate(
                tiempos.begin(),
                tiempos.end(),
                0LL)) / tiempos.size();

        peor = *std::max_element(
            tiempos.begin(),
            tiempos.end());
    }

    auto lentos = std::count_if(
        tiempos.begin(),
        tiempos.end(),
        [](long long tiempo) {
            return tiempo > 16700;
        });

    std::cout
        << "\nCuadros: "
        << tiempos.size()
        << "\nPromedio por cuadro: "
        << promedio << " us"
        << "\nPeor cuadro: "
        << peor << " us"
        << "\nCuadros sobre 16,7 ms: "
        << lentos
        << '\n';

    auto mejor =
        juego.getMarcador().mejorPuntaje();

    std::cout << "Mejor puntaje: ";

    if (mejor.has_value()) {
        std::cout << mejor.value() << '\n';
    } else {
        std::cout
            << "ninguna partida terminada\n";
    }
}

int main() {
    try {
        Juego juego;

        ColaDeComandos cola;

        Grilla<char> pantalla(
            Nivel::ANCHO,
            Nivel::ALTO);

        std::atomic<bool> terminar{false};

        std::vector<long long> tiempos;

        std::exception_ptr errorTeclado;

        {
            ModoTerminal modo;

            limpiarPantalla();

            std::thread teclado([&]() {
                try {
                    while (!terminar.load()) {

                        auto tecla = leerTecla(50);

                        if (tecla.has_value()) {
                            cola.agregar(tecla.value());
                        }
                    }
                } catch (...) {
                    errorTeclado =
                        std::current_exception();

                    terminar.store(true);
                }
            });

            try {
                while (!juego.debeSalir() &&
                       !terminar.load()) {

                    auto inicio = microsegundos();

                    while (auto tecla = cola.sacar()) {

                        juego.aplicarTecla(tecla.value());

                        if (juego.debeSalir()) {
                            break;
                        }
                    }

                    if (juego.debeSalir()) {
                        break;
                    }

                    juego.avanzarCuadro();

                    imprimirJuego(juego, pantalla);

                    auto fin = microsegundos();

                    tiempos.push_back(fin - inicio);

                    esperarMilisegundos(50);
                }

            } catch (...) {
                terminar.store(true);
                teclado.join();
                throw;
            }

            terminar.store(true);
            teclado.join();

            if (errorTeclado) {
                std::rethrow_exception(errorTeclado);
            }
        }

        // La terminal ya fue restaurada.
        imprimirResumen(juego, tiempos);

        return 0;

    } catch (const std::exception& e) {

        std::cerr
            << "Error: "
            << e.what()
            << '\n';

        return 1;
    }
}