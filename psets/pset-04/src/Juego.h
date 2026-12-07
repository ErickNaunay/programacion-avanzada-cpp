#pragma once

#include "ColaDeComandos.h"
#include "Marcador.h"
#include "Nivel.h"
#include "Oleadas.h"

#include <algorithm>
#include <map>
#include <memory>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

// Estados posibles de la partida y acciones del teclado.
enum class EstadoPartida { Jugando, Ganada, Perdida };
enum class Comando { Izquierda, Derecha, Disparar, Reiniciar, Salir };

// Coordina niveles, nave, enemigos, proyectiles y colisiones.
class Juego {
private:
    std::vector<Nivel> niveles;
    std::vector<std::unique_ptr<Enemigo>> enemigos;
    std::vector<std::unique_ptr<Proyectil>> proyectiles;
    Grilla<char> pantalla;
    Grilla<int> bunkeres;
    NaveJugador nave;
    Marcador marcador;
    int numeroOleada = 1;
    int cuadro = 0;
    EstadoPartida estado = EstadoPartida::Jugando;
    bool salir = false;

    // Carga enemigos y bunkeres; borra los disparos de la oleada anterior.
    void cargarOleada() {
        enemigos.clear();
        proyectiles.clear();

        for (int y = 0; y < 20; ++y) {
            for (int x = 0; x < 60; ++x) {
                bunkeres.at(x, y) = 0;
            }
        }

        const auto& filas = niveles.at(numeroOleada - 1).getFilas();
        for (int y = 0; y < static_cast<int>(filas.size()); ++y) {
            for (int x = 0; x < 60; ++x) {
                char simbolo = filas[y][x];
                if (simbolo == '#') {
                    bunkeres.at(x, y) = 3;
                } else if (esTipoEnemigo(simbolo)) {
                    enemigos.push_back(crearEnemigo(simbolo, Vector2D(x, y)));
                }
            }
        }
    }

    // Registra el resultado cuando la partida termina.
    void terminar(EstadoPartida resultado) {
        if (estado == EstadoPartida::Jugando) {
            estado = resultado;
            marcador.terminarPartida();
        }
    }

    // Comprueba choques con bunkeres, enemigos y nave.
    void revisarColisiones() {
        for (auto& proyectil : proyectiles) {
            if (!proyectil->estaActivo()) continue;

            Vector2D p = proyectil->posicion();
            int x = p.getX();
            int y = p.getY();

            if (x < 0 || x >= 60 || y < 0 || y >= 20) {
                proyectil->recibirImpacto();
                continue;
            }

            if (bunkeres.at(x, y) > 0) {
                --bunkeres.at(x, y);
                proyectil->recibirImpacto();
                continue;
            }

            if (proyectil->esDelJugador()) {
                auto enemigo = std::find_if(enemigos.begin(), enemigos.end(),
                    [p](const std::unique_ptr<Enemigo>& e) {
                        return e->estaVivo() && e->posicion() == p;
                    });

                if (enemigo != enemigos.end()) {
                    (*enemigo)->recibirImpacto();
                    proyectil->recibirImpacto();
                    if (!(*enemigo)->estaVivo()) {
                        marcador.sumar((*enemigo)->getPuntos());
                    }
                }
            } else if (p == nave.posicion() && nave.getVidas() > 0) {
                nave.recibirImpacto();
                proyectil->recibirImpacto();
            }
        }

        for (const auto& enemigo : enemigos) {
            if (!enemigo->estaVivo()) continue;
            Vector2D p = enemigo->posicion();
            if (p.getX() >= 0 && p.getX() < 60 &&
                p.getY() >= 0 && p.getY() < 20) {
                bunkeres.at(p.getX(), p.getY()) = 0;
            }
            if (p.getY() >= 19) {
                nave.destruir();
            }
        }
    }

    // Retira objetos destruidos usando remove_if y erase.
    void quitarDestruidos() {
        proyectiles.erase(
            std::remove_if(proyectiles.begin(), proyectiles.end(),
                [](const std::unique_ptr<Proyectil>& p) {
                    return !p->estaActivo();
                }),
            proyectiles.end());

        enemigos.erase(
            std::remove_if(enemigos.begin(), enemigos.end(),
                [](const std::unique_ptr<Enemigo>& e) {
                    return !e->estaVivo();
                }),
            enemigos.end());
    }

public:
    explicit Juego(std::vector<std::vector<std::string>> descripciones = crearOleadas())
        : pantalla(60, 20), bunkeres(60, 20) {
        if (descripciones.empty()) {
            throw std::invalid_argument("no hay oleadas");
        }

        // Primero se validan todas las oleadas, antes de iniciar el juego.
        for (auto& descripcion : descripciones) {
            niveles.emplace_back(std::move(descripcion));
        }
        cargarOleada();
    }

    int getCuadro() const { return cuadro; }
    int getOleada() const { return numeroOleada; }
    int getVidas() const { return nave.getVidas(); }
    int getPuntos() const { return marcador.getPuntos(); }
    int getCantidadEnemigos() const { return static_cast<int>(enemigos.size()); }
    int getCantidadProyectiles() const { return static_cast<int>(proyectiles.size()); }
    int getPartidasTerminadas() const { return marcador.partidasTerminadas(); }
    EstadoPartida getEstado() const { return estado; }
    bool quiereSalir() const { return salir; }
    Vector2D getPosicionNave() const { return nave.posicion(); }
    const Marcador& getMarcador() const { return marcador; }
    const Grilla<int>& getBunkeres() const { return bunkeres; }

    std::optional<Vector2D> buscarEnemigo(char simbolo) const {
        auto encontrado = std::find_if(enemigos.begin(), enemigos.end(),
            [simbolo](const std::unique_ptr<Enemigo>& e) {
                return e->simbolo() == simbolo;
            });
        if (encontrado == enemigos.end()) return std::nullopt;
        return (*encontrado)->posicion();
    }

    // Reinicia puntos, nave, vidas y oleada.
    void nuevaPartida() {
        nave = NaveJugador();
        marcador.nuevaPartida();
        numeroOleada = 1;
        cuadro = 0;
        estado = EstadoPartida::Jugando;
        cargarOleada();
    }

    // Procesa a/d/espacio/r/q y respeta el estado de la partida.
    void aplicarTecla(char tecla) {
        static const std::map<char, Comando> teclas = {
            {'a', Comando::Izquierda}, {'A', Comando::Izquierda},
            {'d', Comando::Derecha}, {'D', Comando::Derecha},
            {' ', Comando::Disparar},
            {'r', Comando::Reiniciar}, {'R', Comando::Reiniciar},
            {'q', Comando::Salir}, {'Q', Comando::Salir}
        };

        auto encontrada = teclas.find(tecla);
        if (encontrada == teclas.end()) return;

        Comando comando = encontrada->second;
        if (comando == Comando::Salir) {
            salir = true;
            return;
        }

        if (estado != EstadoPartida::Jugando) {
            if (comando == Comando::Reiniciar) nuevaPartida();
            return;
        }

        switch (comando) {
            case Comando::Izquierda:
                nave.moverIzquierda();
                break;
            case Comando::Derecha:
                nave.moverDerecha();
                break;
            case Comando::Disparar:
                // Los disparos usan el ultimo cuadro ya completado.
                if (nave.puedeDisparar(cuadro)) {
                    proyectiles.push_back(std::make_unique<Proyectil>(
                        nave.posicion() + Vector2D(0, -1), true));
                }
                break;
            case Comando::Reiniciar:
            case Comando::Salir:
                break;
        }
    }

    // Ejecuta un cuadro: mover, disparar, colisiones y fin de oleada.
    void avanzarCuadro() {
        if (estado != EstadoPartida::Jugando) return;
        ++cuadro;

        // 1. Primero avanzan los proyectiles que ya existian.
        for (auto& proyectil : proyectiles) {
            proyectil->mover(cuadro, nave.posicion().getX());
        }

        // 2. Se mueven los enemigos y nacen sus nuevos disparos.
        for (auto& enemigo : enemigos) {
            if (!enemigo->estaVivo()) continue;
            enemigo->mover(cuadro, nave.posicion().getX());
            for (const Vector2D& p : enemigo->generarDisparos(cuadro)) {
                proyectiles.push_back(std::make_unique<Proyectil>(p, false));
            }
        }

        // 3. Colisiones y retiro de entidades destruidas.
        revisarColisiones();
        quitarDestruidos();

        // 4. Comprobar si se gano, perdio o viene otra oleada.
        if (nave.getVidas() == 0) {
            terminar(EstadoPartida::Perdida);
        } else if (enemigos.empty()) {
            if (numeroOleada == static_cast<int>(niveles.size())) {
                terminar(EstadoPartida::Ganada);
            } else {
                ++numeroOleada;
                cargarOleada();
            }
        }
    }

    // Construye el tablero de 60 x 20 que se imprime en terminal.
    std::string dibujar() {
        for (int y = 0; y < 20; ++y) {
            for (int x = 0; x < 60; ++x) {
                char simbolo = ' ';
                int resistencia = bunkeres.at(x, y);
                if (resistencia == 3) simbolo = '#';
                if (resistencia == 2) simbolo = '+';
                if (resistencia == 1) simbolo = '.';
                pantalla.at(x, y) = simbolo;
            }
        }

        for (const auto& proyectil : proyectiles) proyectil->dibujar(pantalla);
        for (const auto& enemigo : enemigos) enemigo->dibujar(pantalla);
        if (nave.getVidas() > 0) nave.dibujar(pantalla);

        std::ostringstream salidaPantalla;
        salidaPantalla << "Puntos: " << marcador.getPuntos()
                      << "  Vidas: " << nave.getVidas()
                      << "  Oleada: " << numeroOleada
                      << "  Cuadro: " << cuadro << "\n";
        salidaPantalla << "+" << std::string(60, '-') << "+\n";
        for (int y = 0; y < 20; ++y) {
            salidaPantalla << '|';
            for (int x = 0; x < 60; ++x) {
                salidaPantalla << pantalla.at(x, y);
            }
            salidaPantalla << "|\n";
        }
        salidaPantalla << "+" << std::string(60, '-') << "+\n";

        if (estado == EstadoPartida::Ganada) {
            salidaPantalla << "GANASTE!  r = volver a jugar  q = salir";
        } else if (estado == EstadoPartida::Perdida) {
            salidaPantalla << "PERDISTE!  r = volver a jugar  q = salir";
        } else {
            salidaPantalla << "a/d = mover  espacio = disparar  q = salir";
        }
        salidaPantalla << "\n";
        return salidaPantalla.str();
    }
};
