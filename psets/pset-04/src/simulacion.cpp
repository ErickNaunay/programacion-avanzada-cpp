
#include <atomic> 
#include <iostream>
#include <string>
#include <thread>
#include <vector> 

#include "cola_comandos.h"
#include "juego.h"

int main() {
    // Tres oleadas de enemigos y bunkeres.
    std::vector<std::vector<std::string>> niveles = {
        {
            "                                                            ",
            "     W          M          W          M                     ", 
            "                                                            ",
            "          N                                                 ",
            "                                                            ",
            "          ######              ######                        " 
        },
        {
            "                                                            ",
            " W       M       W       M       W       M                  ",
            "                                                            ",
            "             N                                              ",
            "                                                            ",
            "     ######          ######          ######                 "
        },
        {
            "                                                            ",
            " W    M    N    M    W    M    N    M    W                  ",
            "                                                            ",
            "          N                                                 ",
            "                                                            ",
            "  ######       ######       ######       ######             "
        }
    };

    try {
        Juego juego(niveles);
        ColaDeComandos cola;

        std::atomic<int> teclasEnviadas{0};

        // Hilo que genera un guion de teclas.
        std::thread hiloGuion([&]() {
            for (int i = 0; i < 5400; i++) {
                char tecla;

                if (i % 12 == 0) {
                    tecla = 'a';
                } else if (i % 12 == 6) {
                    tecla = 'd';
                } else if (i % 5 == 0) {
                    tecla = ' ';
                } else if (i == 1000 || i == 3000) {
                    tecla = 'r';
                } else {
                    tecla = ' ';
                }

                cola.agregar(tecla);
                teclasEnviadas.fetch_add(1);
            }
        });

        int teclasProcesadas = 0;

        // El hilo principal ejecuta 3000 cuadros.
        for (int i = 0; i < 3000; i++) {
            while (true) {
                std::optional<char> tecla = cola.sacar();

                if (!tecla.has_value()) {
                    break;
                }

                juego.procesarComando(*tecla);
                teclasProcesadas++;
            }

            juego.avanzarCuadro();
        }

        hiloGuion.join();

        // Procesar las teclas restantes.
        while (true) {
            std::optional<char> tecla = cola.sacar();

            if (!tecla.has_value()) {
                break;
            }

            juego.procesarComando(*tecla);
            teclasProcesadas++;
        }

        int enviadas = teclasEnviadas.load();

        std::cout << "Teclas enviadas: " << enviadas << '\n';
        std::cout << "Teclas procesadas: " << teclasProcesadas << '\n';
        std::cout << "Partidas terminadas: "
                  << juego.partidasTerminadas() << '\n';
        std::cout << "Oleada actual: "
                  << juego.getOleada() << '\n';

        if (enviadas == teclasProcesadas) {
            std::cout << "Cuadra\n";
            return 0;
        }

        std::cout << "No cuadra\n";
        return 1;

    } catch (const std::exception& error) {
        std::cerr << "Error en simulacion: "
                  << error.what() << '\n';
        return 1;
    }
}
