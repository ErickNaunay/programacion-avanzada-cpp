#pragma once

#include "nivel.h"
#include "oleadas.h"
#include "nave_jugador.h"
#include "proyectil.h"
#include "marcador.h"

#include <vector>
#include <memory>
#include <string>
#include <optional>
#include <algorithm>
#include <map>
#include <stdexcept>
#include <utility>
#include <cstddef>

enum class EstadoJuego {
    EnCurso,
    Ganado,
    Perdido
};

enum class Comando {
    Izquierda,
    Derecha,
    Disparar,
    Reiniciar,
    Salir
};

class Juego {
private:
    std::vector<std::vector<std::string>> oleadas;

    std::size_t oleadaActual = 0;
    int cuadro = 0;

    NaveJugador nave;
    Marcador marcador;

    Grilla<int> bunkeres{Nivel::ANCHO, Nivel::ALTO};

    std::vector<std::unique_ptr<Enemigo>> enemigos;
    std::vector<std::unique_ptr<Proyectil>> proyectiles;

    EstadoJuego estado = EstadoJuego::EnCurso;
    bool salir = false;

    const std::map<char, Comando> comandos{
        {'a', Comando::Izquierda},
        {'A', Comando::Izquierda},
        {'d', Comando::Derecha},
        {'D', Comando::Derecha},
        {' ', Comando::Disparar},
        {'r', Comando::Reiniciar},
        {'R', Comando::Reiniciar},
        {'q', Comando::Salir},
        {'Q', Comando::Salir}
    };

    void cargarOleada(std::size_t indice) {
        Nivel nivel(oleadas.at(indice));

        enemigos = nivel.extraerEnemigos();
        bunkeres = nivel.extraerBunkeres();

        proyectiles.clear();

        oleadaActual = indice;
    }

    void terminarPartida(EstadoJuego resultado) {
        if (estado == EstadoJuego::EnCurso) {
            marcador.terminarPartida();
            estado = resultado;
        }
    }

    void reiniciarPartida() {
        cargarOleada(0);

        nave = NaveJugador();
        marcador.reiniciar();

        cuadro = 0;
        estado = EstadoJuego::EnCurso;
    }

    std::optional<Comando>
    buscarComando(char tecla) const {
        auto it = comandos.find(tecla);

        if (it == comandos.end()) {
            return std::nullopt;
        }

        return it->second;
    }

    std::optional<std::size_t>
    buscarEnemigo(Vector2D posicion) const {

        auto it = std::find_if(
            enemigos.begin(),
            enemigos.end(),
            [&](const auto& enemigo) {
                return !enemigo->estaDestruida() &&
                       enemigo->getPosicion() == posicion;
            });

        if (it == enemigos.end()) {
            return std::nullopt;
        }

        return static_cast<std::size_t>(
            it - enemigos.begin());
    }

    void dispararJugador() {
        auto disparo = nave.disparar(cuadro);

        if (disparo.has_value()) {
            proyectiles.push_back(
                std::make_unique<Proyectil>(
                    std::move(disparo.value())));
        }
    }

    void moverProyectiles() {
        for (auto& proyectil : proyectiles) {
            proyectil->mover();
        }
    }

    void moverEnemigos() {
        for (auto& enemigo : enemigos) {

            if (enemigo->estaDestruida()) {
                continue;
            }

            enemigo->mover(cuadro, Nivel::ANCHO);

            if (enemigo->debeDisparar(cuadro)) {

                Vector2D posicion =
                    enemigo->getPosicion() +
                    Vector2D(0, 1);

                proyectiles.push_back(
                    std::make_unique<Proyectil>(
                        posicion, false));
            }
        }
    }

    void colisionesFueraDelCampo() {
        for (auto& proyectil : proyectiles) {

            if (proyectil->fueraDelCampo(
                    Nivel::ANCHO, Nivel::ALTO)) {

                proyectil->recibirImpacto();
            }
        }
    }

    void colisionesProyectilesBunkeres() {
        for (auto& proyectil : proyectiles) {

            if (proyectil->estaDestruida()) {
                continue;
            }

            Vector2D posicion =
                proyectil->getPosicion();

            int& resistencia = bunkeres.at(
                posicion.getX(),
                posicion.getY());

            if (resistencia > 0) {
                resistencia--;
                proyectil->recibirImpacto();
            }
        }
    }

    void colisionesProyectilesEnemigos() {
        for (auto& proyectil : proyectiles) {

            if (proyectil->estaDestruida() ||
                !proyectil->esDelJugador()) {

                continue;
            }

            auto indice = buscarEnemigo(
                proyectil->getPosicion());

            if (!indice.has_value()) {
                continue;
            }

            auto& enemigo = enemigos[indice.value()];

            enemigo->recibirImpacto();
            proyectil->recibirImpacto();

            if (enemigo->estaDestruida()) {
                marcador.sumarPuntos(
                    enemigo->getPuntos());
            }
        }
    }

    void colisionesProyectilesNave() {
        for (auto& proyectil : proyectiles) {

            if (proyectil->estaDestruida() ||
                proyectil->esDelJugador()) {

                continue;
            }

            if (proyectil->getPosicion() ==
                nave.getPosicion()) {

                nave.recibirImpacto();
                proyectil->recibirImpacto();
            }
        }
    }

    void colisionesEnemigosBunkeres() {
        for (const auto& enemigo : enemigos) {

            if (enemigo->estaDestruida()) {
                continue;
            }

            Vector2D posicion =
                enemigo->getPosicion();

            int x = posicion.getX();
            int y = posicion.getY();

            if (x >= 0 && x < Nivel::ANCHO &&
                y >= 0 && y < Nivel::ALTO) {

                bunkeres.at(x, y) = 0;
            }
        }
    }

    void comprobarInvasion() {
        bool invasion = std::any_of(
            enemigos.begin(),
            enemigos.end(),
            [](const auto& enemigo) {
                return !enemigo->estaDestruida() &&
                       enemigo->getPosicion().getY()
                           >= Nivel::ALTO - 1;
            });

        if (invasion) {
            while (!nave.estaDestruida()) {
                nave.recibirImpacto();
            }
        }
    }

    void resolverColisiones() {
        colisionesFueraDelCampo();
        colisionesProyectilesBunkeres();
        colisionesProyectilesEnemigos();
        colisionesProyectilesNave();
        colisionesEnemigosBunkeres();
        comprobarInvasion();
    }

    void eliminarDestruidos() {
        std::erase_if(
            proyectiles,
            [](const auto& proyectil) {
                return proyectil->estaDestruida();
            });

        std::erase_if(
            enemigos,
            [](const auto& enemigo) {
                return enemigo->estaDestruida();
            });
    }

    void comprobarEstado() {
        // La derrota tiene prioridad.
        if (nave.estaDestruida()) {
            terminarPartida(EstadoJuego::Perdido);
            return;
        }

        if (!enemigos.empty()) {
            return;
        }

        if (oleadaActual + 1 < oleadas.size()) {
            cargarOleada(oleadaActual + 1);
        } else {
            terminarPartida(EstadoJuego::Ganado);
        }
    }

public:
    explicit Juego(
        std::vector<std::vector<std::string>>
            configuraciones = crearOleadas())

        : oleadas(std::move(configuraciones)) {

        if (oleadas.empty()) {
            throw std::invalid_argument(
                "no hay oleadas");
        }

        // Validar todas las oleadas al construir.
        for (const auto& descripcion : oleadas) {
            Nivel nivel(descripcion);
        }

        cargarOleada(0);
    }

    void aplicarTecla(char tecla) {
        if (salir) {
            return;
        }

        auto comando = buscarComando(tecla);

        if (!comando.has_value()) {
            return;
        }

        if (comando.value() == Comando::Salir) {
            salir = true;
            return;
        }

        if (estado != EstadoJuego::EnCurso) {

            if (comando.value() == Comando::Reiniciar) {
                reiniciarPartida();
            }

            return;
        }

        switch (comando.value()) {

            case Comando::Izquierda:
                nave.moverIzquierda();
                break;

            case Comando::Derecha:
                nave.moverDerecha();
                break;

            case Comando::Disparar:
                dispararJugador();
                break;

            case Comando::Reiniciar:
            case Comando::Salir:
                break;
        }
    }

    void avanzarCuadro() {
        if (salir ||
            estado != EstadoJuego::EnCurso) {

            return;
        }

        cuadro++;

        moverProyectiles();
        moverEnemigos();

        resolverColisiones();
        eliminarDestruidos();

        comprobarEstado();
    }

    void dibujar(Grilla<char>& pantalla) const {

        for (int y = 0; y < Nivel::ALTO; y++) {
            for (int x = 0; x < Nivel::ANCHO; x++) {

                char simbolo = ' ';

                switch (bunkeres.at(x, y)) {
                    case 3:
                        simbolo = '#';
                        break;

                    case 2:
                        simbolo = '+';
                        break;

                    case 1:
                        simbolo = '.';
                        break;

                    default:
                        break;
                }

                pantalla.at(x, y) = simbolo;
            }
        }

        for (const auto& enemigo : enemigos) {
            enemigo->dibujar(pantalla);
        }

        for (const auto& proyectil : proyectiles) {
            proyectil->dibujar(pantalla);
        }

        nave.dibujar(pantalla);
    }

    int getCuadro() const {
        return cuadro;
    }

    std::size_t getOleadaActual() const {
        return oleadaActual + 1;
    }

    std::size_t getCantidadOleadas() const {
        return oleadas.size();
    }

    EstadoJuego getEstado() const {
        return estado;
    }

    bool debeSalir() const {
        return salir;
    }

    const NaveJugador& getNave() const {
        return nave;
    }

    const Marcador& getMarcador() const {
        return marcador;
    }

    const Grilla<int>& getBunkeres() const {
        return bunkeres;
    }

    std::size_t cantidadEnemigos() const {
        return enemigos.size();
    }

    std::size_t cantidadProyectiles() const {
        return proyectiles.size();
    }
};