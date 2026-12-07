#include "juego.h"
#include "cola_de_comandos.h"

#include <iostream>
#include <thread>
#include <atomic>
#include <string>
#include <exception>

int main() {

    try {
        Juego juego;

        ColaDeComandos cola;

        std::atomic<int> enviadas{0};

        int procesadas = 0;

        std::exception_ptr errorProductor;

        std::thread productor([&]() {

            try {
                const std::string guion = "aa ddr";

                for (int i = 0; i < 900; i++) {

                    for (char tecla : guion) {

                        cola.agregar(tecla);

                        enviadas.fetch_add(1);
                    }
                }

            } catch (...) {

                errorProductor =
                    std::current_exception();
            }
        });

        auto procesarTeclas = [&]() {

            while (auto tecla = cola.sacar()) {

                juego.aplicarTecla(tecla.value());

                procesadas++;
            }
        };

        try {
            for (int cuadro = 0;
                 cuadro < 3000;
                 cuadro++) {

                procesarTeclas();

                juego.avanzarCuadro();
            }

        } catch (...) {

            productor.join();

            throw;
        }

        productor.join();

        if (errorProductor) {
            std::rethrow_exception(errorProductor);
        }

        // Procesar las teclas restantes.
        procesarTeclas();

        std::cout
            << "Teclas enviadas: "
            << enviadas.load()
            << '\n';

        std::cout
            << "Teclas procesadas: "
            << procesadas
            << '\n';

        std::cout
            << "Partidas terminadas: "
            << juego.getMarcador().partidasTerminadas()
            << '\n';

        std::cout
            << "Oleada actual: "
            << juego.getOleadaActual()
            << '\n';

        if (enviadas.load() == procesadas) {

            std::cout << "Cuadra\n";

            return 0;
        }

        std::cout << "No cuadra\n";

        return 1;

    } catch (const std::exception& e) {

        std::cerr
            << "Error: "
            << e.what()
            << '\n';

        return 1;
    }
}