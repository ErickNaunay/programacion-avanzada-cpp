#pragma once

#include <algorithm>
#include <map>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "enemigos.h"
#include "grilla.h"
#include "marcador.h"
#include "nave.h"
#include "nivel.h"
#include "proyectil.h"

class Juego {
public:
    static constexpr int ANCHO = 60;
    static constexpr int ALTO = 20;

    explicit Juego(std::vector<Nivel> nuevosNiveles)
        : nave(), marcador(), niveles(std::move(nuevosNiveles)), bunkeres(ANCHO, ALTO),
          cuadro(0), oleadaActual(0), partidaTerminada(false), victoria(false), salir(false) {
        if (niveles.size() < 3) {
            throw std::invalid_argument("se requieren al menos 3 oleadas");
        }
        comandos['a'] = Comando::Izquierda;
        comandos['A'] = Comando::Izquierda;
        comandos['d'] = Comando::Derecha;
        comandos['D'] = Comando::Derecha;
        comandos[' '] = Comando::Disparar;
        comandos['r'] = Comando::Reiniciar;
        comandos['R'] = Comando::Reiniciar;
        comandos['q'] = Comando::Salir;
        comandos['Q'] = Comando::Salir;
        cargarOleada();
    }

    void aplicarTecla(char tecla) {
        auto it = comandos.find(tecla);
        if (it == comandos.end()) {
            return;
        }

        Comando comando = it->second;
        if (partidaTerminada && comando != Comando::Reiniciar && comando != Comando::Salir) {
            return;
        }

        if (comando == Comando::Izquierda) {
            nave.moverIzquierda();
        } else if (comando == Comando::Derecha) {
            nave.moverDerecha();
        } else if (comando == Comando::Disparar) {
            dispararJugador();
        } else if (comando == Comando::Reiniciar) {
            if (partidaTerminada) {
                reiniciarPartida();
            }
        } else if (comando == Comando::Salir) {
            salir = true;
        }
    }

    void avanzarCuadro() {
        if (partidaTerminada) {
            return;
        }

        cuadro++;
        moverProyectiles();
        moverEnemigosYDisparar();
        resolverColisiones();
        retirarDestruidos();
        revisarEstado();
    }

    Grilla<char> dibujar() const {
        Grilla<char> pantalla(ANCHO, ALTO);
        for (int y = 0; y < ALTO; y++) {
            for (int x = 0; x < ANCHO; x++) {
                pantalla.at(x, y) = ' ';
            }
        }

        for (int y = 0; y < ALTO; y++) {
            for (int x = 0; x < ANCHO; x++) {
                int resistencia = bunkeres.at(x, y);
                if (resistencia == 3) pantalla.at(x, y) = '#';
                if (resistencia == 2) pantalla.at(x, y) = '+';
                if (resistencia == 1) pantalla.at(x, y) = '.';
            }
        }

        for (const auto& enemigo : enemigos) {
            Vector2D p = enemigo->getPosicion();
            if (dentroDelCampo(p)) {
                pantalla.at(p.getX(), p.getY()) = enemigo->simbolo();
            }
        }

        for (const auto& proyectil : proyectiles) {
            Vector2D p = proyectil->getPosicion();
            if (dentroDelCampo(p)) {
                pantalla.at(p.getX(), p.getY()) = proyectil->simbolo();
            }
        }

        if (!nave.estaDestruida()) {
            Vector2D p = nave.getPosicion();
            pantalla.at(p.getX(), p.getY()) = nave.simbolo();
        }
        return pantalla;
    }

    bool termino() const { return partidaTerminada; }
    bool gano() const { return victoria; }
    bool debeSalir() const { return salir; }
    int getCuadro() const { return cuadro; }
    int getOleadaActual() const { return oleadaActual + 1; }
    int getVidas() const { return nave.getVidas(); }
    int getPuntaje() const { return marcador.getPuntaje(); }
    int partidasTerminadas() const { return marcador.partidasTerminadas(); }
    std::optional<int> mejorPuntaje() const { return marcador.mejorPuntaje(); }
    int cantidadEnemigos() const { return static_cast<int>(enemigos.size()); }
    int cantidadProyectiles() const { return static_cast<int>(proyectiles.size()); }

    int resistenciaBunker(int x, int y) const { return bunkeres.at(x, y); }

    // Ayudas para pruebas: no cambian las reglas del juego.
    void agregarProyectilParaPrueba(Vector2D posicion, TipoProyectil tipo) {
        proyectiles.push_back(std::make_unique<Proyectil>(posicion, tipo));
    }

    void avanzarHastaResolverColisionesParaPrueba() {
        resolverColisiones();
        retirarDestruidos();
        revisarEstado();
    }

private:
    enum class Comando {
        Izquierda,
        Derecha,
        Disparar,
        Reiniciar,
        Salir
    };

    NaveJugador nave;
    Marcador marcador;
    std::vector<Nivel> niveles;
    std::vector<std::unique_ptr<Enemigo>> enemigos;
    std::vector<std::unique_ptr<Proyectil>> proyectiles;
    Grilla<int> bunkeres;
    int cuadro;
    int oleadaActual;
    bool partidaTerminada;
    bool victoria;
    bool salir;
    std::map<char, Comando> comandos;

    static bool dentroDelCampo(const Vector2D& p) {
        return p.getX() >= 0 && p.getX() < ANCHO && p.getY() >= 0 && p.getY() < ALTO;
    }

    void dispararJugador() {
        if (!nave.puedeDisparar(cuadro)) {
            return;
        }
        Vector2D p = nave.getPosicion();
        proyectiles.push_back(std::make_unique<Proyectil>(
            Vector2D(p.getX(), p.getY() - 1), TipoProyectil::Jugador));
        nave.registrarDisparo(cuadro);
    }

    void moverProyectiles() {
        for (auto& proyectil : proyectiles) {
            proyectil->mover();
            if (!dentroDelCampo(proyectil->getPosicion())) {
                proyectil->destruir();
            }
        }
    }

    void moverEnemigosYDisparar() {
        for (auto& enemigo : enemigos) {
            enemigo->mover(cuadro);
            if (enemigo->debeDisparar(cuadro)) {
                proyectiles.push_back(enemigo->disparar());
            }
        }
    }

    void resolverColisiones() {
        // Proyectiles contra bunkeres, enemigos y nave.
        for (auto& proyectil : proyectiles) {
            if (proyectil->estaDestruida()) {
                continue;
            }

            Vector2D p = proyectil->getPosicion();
            if (!dentroDelCampo(p)) {
                proyectil->destruir();
                continue;
            }

            if (bunkeres.at(p.getX(), p.getY()) > 0) {
                bunkeres.at(p.getX(), p.getY())--;
                proyectil->destruir();
                continue;
            }

            if (proyectil->getTipo() == TipoProyectil::Jugador) {
                auto it = std::find_if(enemigos.begin(), enemigos.end(),
                    [&p](const std::unique_ptr<Enemigo>& enemigo) {
                        return !enemigo->estaDestruida() && enemigo->getPosicion() == p;
                    });
                if (it != enemigos.end()) {
                    (*it)->recibirImpacto();
                    proyectil->destruir();
                    if ((*it)->estaDestruida()) {
                        marcador.sumarPuntos((*it)->puntos());
                    }
                }
            } else if (!nave.estaDestruida() && nave.getPosicion() == p) {
                nave.recibirImpacto();
                proyectil->destruir();
            }
        }

        // Enemigos contra bunkeres y fila de la nave.
        for (auto& enemigo : enemigos) {
            if (enemigo->estaDestruida()) {
                continue;
            }
            Vector2D p = enemigo->getPosicion();
            if (dentroDelCampo(p) && bunkeres.at(p.getX(), p.getY()) > 0) {
                bunkeres.at(p.getX(), p.getY()) = 0;
            }
            if (p.getY() >= 19) {
                nave.destruir();
            }
        }
    }

    void retirarDestruidos() {
        enemigos.erase(std::remove_if(enemigos.begin(), enemigos.end(),
            [](const std::unique_ptr<Enemigo>& enemigo) {
                return enemigo->estaDestruida();
            }), enemigos.end());

        proyectiles.erase(std::remove_if(proyectiles.begin(), proyectiles.end(),
            [](const std::unique_ptr<Proyectil>& proyectil) {
                return proyectil->estaDestruida();
            }), proyectiles.end());
    }

    void revisarEstado() {
        if (nave.getVidas() <= 0) {
            terminarPartida(false);
            return;
        }

        if (enemigos.empty()) {
            if (oleadaActual + 1 >= static_cast<int>(niveles.size())) {
                terminarPartida(true);
            } else {
                oleadaActual++;
                proyectiles.clear();
                cargarOleada();
            }
        }
    }

    void terminarPartida(bool ganoPartida) {
        if (!partidaTerminada) {
            victoria = ganoPartida;
            partidaTerminada = true;
            marcador.terminarPartida();
        }
    }

    void reiniciarPartida() {
        nave.reiniciar();
        marcador.reiniciar();
        cuadro = 0;
        oleadaActual = 0;
        partidaTerminada = false;
        victoria = false;
        proyectiles.clear();
        cargarOleada();
    }

    void cargarOleada() {
        enemigos.clear();
        for (int y = 0; y < ALTO; y++) {
            for (int x = 0; x < ANCHO; x++) {
                bunkeres.at(x, y) = 0;
            }
        }

        const auto& descripcion = niveles[oleadaActual].getDescripcion();
        for (int y = 0; y < static_cast<int>(descripcion.size()); y++) {
            for (int x = 0; x < ANCHO; x++) {
                char caracter = descripcion[y][x];
                if (caracter == '#') {
                    bunkeres.at(x, y) = 3;
                } else if (esCaracterDeEnemigo(caracter)) {
                    enemigos.push_back(crearEnemigo(caracter, Vector2D(x, y)));
                }
            }
        }
    }
};
