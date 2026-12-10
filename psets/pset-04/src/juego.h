
#pragma once
#include <algorithm>
#include <functional>
#include <map>
#include <memory>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
#include "enemigos.h"
#include "marcador.h"
#include "nave.h"
#include "nivel.h"
#include "proyectil.h"

class Juego {
private:
    enum class Comando {
        Izquierda,
        Derecha,
        Disparar,
        Reiniciar
    };

    NaveJugador nave;
    Grilla<int> bunkers;

    std::vector<std::unique_ptr<Enemigo>> enemigos;
    std::vector<std::unique_ptr<Proyectil>> proyectiles;

    std::vector<std::vector<std::string>> descripciones;
    Marcador marcador;

    std::map<char, Comando> controles;

    int cuadro;
    int oleada;
    bool terminado;
    bool victoria;

    std::optional<std::size_t> buscarEnemigoEn(
        const Vector2D& posicion
    ) const {
        auto encontrado = std::find_if(
            enemigos.begin(),
            enemigos.end(),
            [&](const std::unique_ptr<Enemigo>& enemigo) {
                return enemigo->getPosicion() == posicion;
            }
        );

        if (encontrado == enemigos.end()) {
            return std::nullopt;
        }

        return static_cast<std::size_t>(
            std::distance(enemigos.begin(), encontrado)
        );
    }

    void cargarOleada(int indice) {
        Nivel nivel(descripciones.at(indice));

        bunkers = std::move(nivel.getBunkers());
        enemigos = std::move(nivel.getEnemigos());

        proyectiles.clear();
        oleada = indice + 1;
    }

    void finalizarPartida(bool gano) {
        if (terminado) {
            return;
        }

        terminado = true;
        victoria = gano;
        marcador.terminarPartida();
    }

    void comprobarFinDeOleada() {
        if (!enemigos.empty()) {
            return;
        }

        if (oleada >= static_cast<int>(descripciones.size())) {
            finalizarPartida(true);
        } else {
            cargarOleada(oleada);
        }
    }

    void comprobarColisionesProyectiles() {
        auto iterador = proyectiles.begin();

        while (iterador != proyectiles.end()) {
            Proyectil& proyectil = **iterador;
            Vector2D posicion = proyectil.getPosicion();

            bool destruir = false;

            if (proyectil.estaFueraDelCampo()) {
                destruir = true;
            }
            else if (bunkers.at(
                posicion.getX(),
                posicion.getY()
            ) > 0) {
                bunkers.at(
                    posicion.getX(),
                    posicion.getY()
                )--;

                destruir = true;
            }
            else if (proyectil.esDelJugador()) {
                std::optional<std::size_t> indice =
                    buscarEnemigoEn(posicion);

                if (indice.has_value()) {
                    enemigos[*indice]->recibirImpacto(1);
                    destruir = true;
                }
            }
            else if (posicion == nave.getPosicion()) {
                nave.recibirImpacto(1);
                destruir = true;
            }

            if (destruir) {
                iterador = proyectiles.erase(iterador);
            } else {
                ++iterador;
            }
        }
    }

    void comprobarColisionesEnemigos() {
        for (const auto& enemigo : enemigos) {
            Vector2D posicion = enemigo->getPosicion();

            if (posicion.getX() >= 0 &&
                posicion.getX() < 60 &&
                posicion.getY() >= 0 &&
                posicion.getY() < 20) {

                if (bunkers.at(
                    posicion.getX(),
                    posicion.getY()
                ) > 0) {
                    bunkers.at(
                        posicion.getX(),
                        posicion.getY()
                    ) = 0;
                }
            }

            if (posicion.getY() >= 19) {
                nave.recibirImpacto(nave.getVidas());
            }
        }
    }

    void retirarEnemigosDestruidos() {
        for (const auto& enemigo : enemigos) {
            if (enemigo->estaDestruido()) {
                marcador.sumar(enemigo->getPuntos());
            }
        }

        enemigos.erase(
            std::remove_if(
                enemigos.begin(),
                enemigos.end(),
                [](const std::unique_ptr<Enemigo>& enemigo) {
                    return enemigo->estaDestruido();
                }
            ),
            enemigos.end()
        );
    }

public:
    explicit Juego(
        const std::vector<std::vector<std::string>>& niveles
    )
        : bunkers(60, 20),
          descripciones(niveles),
          cuadro(0),
          oleada(0),
          terminado(false),
          victoria(false) {

        if (niveles.size() < 3) {
            throw std::invalid_argument(
                "El juego necesita al menos tres oleadas"
            );
        }

        for (const auto& filas : niveles) {
    Nivel validacion(filas);
    (void)validacion;
}

        controles = {
            {'a', Comando::Izquierda},
            {'A', Comando::Izquierda},
            {'d', Comando::Derecha},
            {'D', Comando::Derecha},
            {' ', Comando::Disparar},
            {'r', Comando::Reiniciar},
            {'R', Comando::Reiniciar}
        };

        cargarOleada(0);
    }

    void procesarComando(char tecla) {
        if (terminado) {
            if (tecla == 'r' || tecla == 'R') {
                reiniciarPartida();
            }
            return;
        }

        auto encontrado = controles.find(tecla);

        if (encontrado == controles.end()) {
            return;
        }

        switch (encontrado->second) {
            case Comando::Izquierda:
                nave.moverIzquierda();
                break;

            case Comando::Derecha:
                nave.moverDerecha();
                break;

            case Comando::Disparar:
                if (nave.disparar(cuadro)) {
                    Vector2D posicion = nave.getPosicion();

                    proyectiles.push_back(
                        std::make_unique<Proyectil>(
                            Vector2D(
                                posicion.getX(),
                                posicion.getY() - 1
                            ),
                            TipoProyectil::Jugador
                        )
                    );
                }
                break;

            case Comando::Reiniciar:
                reiniciarPartida();
                break;
        }
    }

    void avanzarCuadro() {
        if (terminado) {
            return;
        }

        cuadro++;

        for (auto& proyectil : proyectiles) {
            proyectil->actualizar();
        }

        for (auto& enemigo : enemigos) {
            enemigo->mover(cuadro);

            if (enemigo->debeDisparar(cuadro)) {
                Vector2D posicion = enemigo->getPosicion();

                proyectiles.push_back(
                    std::make_unique<Proyectil>(
                        Vector2D(
                            posicion.getX(),
                            posicion.getY() + 1
                        ),
                        TipoProyectil::Enemigo
                    )
                );
            }
        }

        comprobarColisionesProyectiles();
        comprobarColisionesEnemigos();

        retirarEnemigosDestruidos();

        if (nave.estaDestruida()) {
            finalizarPartida(false);
            return;
        }

        comprobarFinDeOleada();
    }

    void reiniciarPartida() {
        nave = NaveJugador();
        marcador.reiniciar();

        cuadro = 0;
        oleada = 0;

        terminado = false;
        victoria = false;

        proyectiles.clear();

        cargarOleada(0);
    }

    std::string renderizar() const {
        Grilla<char> pantalla(60, 20);

        for (int y = 0; y < 20; y++) {
            for (int x = 0; x < 60; x++) {
                pantalla.at(x, y) = ' ';

                if (bunkers.at(x, y) == 3) {
                    pantalla.at(x, y) = '#';
                } else if (bunkers.at(x, y) == 2) {
                    pantalla.at(x, y) = '+';
                } else if (bunkers.at(x, y) == 1) {
                    pantalla.at(x, y) = '.';
                }
            }
        }

        for (const auto& enemigo : enemigos) {
            enemigo->dibujar(pantalla);
        }

        for (const auto& proyectil : proyectiles) {
            Vector2D posicion = proyectil->getPosicion();

            if (posicion.getX() >= 0 &&
                posicion.getX() < 60 &&
                posicion.getY() >= 0 &&
                posicion.getY() < 20) {
                proyectil->dibujar(pantalla);
            }
        }

        nave.dibujar(pantalla);

        std::ostringstream salida;

        salida << "Puntos: " << marcador.getPuntaje()
               << "   Vidas: " << nave.getVidas()
               << "   Oleada: " << oleada << "\n";

        for (int y = 0; y < 20; y++) {
            for (int x = 0; x < 60; x++) {
                salida << pantalla.at(x, y);
            }
            salida << '\n';
        }

        if (terminado) {
            if (victoria) {
                salida << "GANASTE! Presiona R para jugar otra vez o Q para salir.\n";
            } else {
                salida << "PERDISTE! Presiona R para jugar otra vez o Q para salir.\n";
            }
        } else {
            salida << "Controles: A/D mover, ESPACIO disparar, Q salir.\n";
        }

        return salida.str();
    }

    bool estaTerminado() const {
        return terminado;
    }

    bool gano() const {
        return victoria;
    }

    int getCuadro() const {
        return cuadro;
    }

    int getOleada() const {
        return oleada;
    }

    int getVidas() const {
        return nave.getVidas();
    }

    int getPuntaje() const {
        return marcador.getPuntaje();
    }

    int partidasTerminadas() const {
        return marcador.partidasJugadas();
    }

    std::optional<int> mejorPuntaje() const {
        return marcador.mejorPuntaje();
    }

    const NaveJugador& getNave() const {
        return nave;
    }

    const Marcador& getMarcador() const {
        return marcador;
    }
};
