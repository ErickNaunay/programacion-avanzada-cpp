// El juego en la terminal. Es el unico archivo que incluye terminal.h.

#include <algorithm>
#include <atomic>
#include <exception>
#include <iostream>
#include <numeric>
#include <optional>
#include <string>
#include <thread>
#include <vector>

#include "cola_de_comandos.h"
#include "juego.h"
#include "oleadas.h"
#include "terminal.h"

const int PAUSA_ENTRE_CUADROS_MS = 50;
const long long LIMITE_CUADRO_US = 16700;

// RAII: el constructor activa el modo crudo y el destructor lo restaura,
// tambien si una excepcion sale del bloque donde vive.
class ModoTerminal {
public:
    ModoTerminal() {
        activarModoCrudo();
    }

    ~ModoTerminal() {
        restaurarTerminal();
    }

    ModoTerminal(const ModoTerminal& otro) = delete;
    ModoTerminal& operator=(const ModoTerminal& otro) = delete;
};

// RAII para el hilo del teclado: el destructor le avisa con el atomic que
// debe terminar y le hace join(), tambien si el ciclo del juego lanzo.
class HiloDelTeclado {
public:
    HiloDelTeclado(ColaDeComandos& cola) : terminar(false) {
        hilo = std::thread([this, &cola]() {
            while (!terminar) {
                std::optional<char> tecla = leerTecla(20);
                if (tecla.has_value()) {
                    cola.agregar(tecla.value());
                }
            }
        });
    }

    ~HiloDelTeclado() {
        terminar = true;
        if (hilo.joinable()) {
            hilo.join();
        }
    }

    HiloDelTeclado(const HiloDelTeclado& otro) = delete;
    HiloDelTeclado& operator=(const HiloDelTeclado& otro) = delete;

private:
    std::atomic<bool> terminar;
    std::thread hilo;
};

std::string completar(std::string texto, int ancho) {
    if (static_cast<int>(texto.size()) < ancho) {
        texto += std::string(ancho - texto.size(), ' ');
    }
    return texto;
}

std::string lineaDeAbajo(const Juego& juego) {
    if (juego.getEstado() == EstadoPartida::Ganada) {
        return "GANASTE!  r: jugar otra vez   q: salir";
    }
    if (juego.getEstado() == EstadoPartida::Perdida) {
        return "PERDISTE  r: jugar otra vez   q: salir";
    }
    return "a/d: mover   espacio: disparar   q: salir";
}

void imprimirCuadro(const Juego& juego, const Grilla<char>& pantalla) {
    std::string salida;
    salida += completar("Puntos: " + std::to_string(juego.getMarcador().getPuntos()) +
                        "   Vidas: " + std::to_string(juego.getNave().getVidas()) +
                        "   Oleada: " + std::to_string(juego.getOleada()) + "/" +
                        std::to_string(juego.cantidadDeOleadas()), ANCHO_CAMPO + 2) + "\n";
    salida += "+" + std::string(ANCHO_CAMPO, '-') + "+\n";
    for (int y = 0; y < ALTO_CAMPO; y++) {
        salida += "|";
        for (int x = 0; x < ANCHO_CAMPO; x++) {
            salida += pantalla.at(x, y);
        }
        salida += "|\n";
    }
    salida += "+" + std::string(ANCHO_CAMPO, '-') + "+\n";
    salida += completar(lineaDeAbajo(juego), ANCHO_CAMPO + 2) + "\n";
    irAlInicio();
    std::cout << salida << std::flush;
}

// El ciclo del juego. Devuelve cuanto tardo cada cuadro, en microsegundos.
std::vector<long long> jugar(Juego& juego, ColaDeComandos& cola) {
    std::vector<long long> tiempos;
    Grilla<char> pantalla(ANCHO_CAMPO, ALTO_CAMPO, ' ');
    limpiarPantalla();
    while (true) {
        long long inicio = microsegundos();
        while (std::optional<char> tecla = cola.sacar()) {
            juego.aplicarTecla(tecla.value());
        }
        if (juego.quiereSalir()) {
            break;
        }
        juego.avanzarCuadro();
        juego.dibujar(pantalla);
        imprimirCuadro(juego, pantalla);
        tiempos.push_back(microsegundos() - inicio);
        esperarMilisegundos(PAUSA_ENTRE_CUADROS_MS);
    }
    return tiempos;
}

void imprimirResumen(const std::vector<long long>& tiempos, const Marcador& marcador) {
    std::cout << "Cuadros: " << tiempos.size() << "\n";
    if (!tiempos.empty()) {
        long long total = std::accumulate(tiempos.begin(), tiempos.end(), 0LL);
        long long peor = *std::max_element(tiempos.begin(), tiempos.end());
        long long lentos = std::count_if(tiempos.begin(), tiempos.end(),
            [](long long tiempo) { return tiempo > LIMITE_CUADRO_US; });
        std::cout << "Promedio por cuadro: " << total / static_cast<long long>(tiempos.size()) << " us\n";
        std::cout << "Peor cuadro: " << peor << " us\n";
        std::cout << "Cuadros sobre 16,7 ms: " << lentos << "\n";
    }
    std::optional<int> mejor = marcador.mejorPuntaje();
    if (mejor.has_value()) {
        std::cout << "Mejor puntaje: " << mejor.value() << "\n";
    } else {
        std::cout << "Mejor puntaje: ninguna partida terminada\n";
    }
}

int main() {
    try {
        // Las oleadas se validan aqui, antes de tocar la terminal.
        Juego juego(oleadasDelJuego());
        ColaDeComandos cola;
        std::vector<long long> tiempos;
        {
            ModoTerminal modo;
            HiloDelTeclado teclado(cola);
            tiempos = jugar(juego, cola);
        }
        // Aqui ya se hizo join() al hilo y la terminal esta restaurada.
        imprimirResumen(tiempos, juego.getMarcador());
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
    return 0;
}