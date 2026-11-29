#pragma once

#include <algorithm>
#include <map>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "enemigos.h"
#include "grilla.h"
#include "jugador.h"
#include "marcador.h"
#include "nivel.h"

class Juego {
public:
    Juego(std::vector<std::vector<std::string>> descripciones)
        : bunkeres(60, 20) {
        for (std::vector<std::string>& descripcion : descripciones) {
            niveles.emplace_back(std::move(descripcion));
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

        nuevaPartida();
    }

    void aplicarTecla(char tecla) {
        auto encontrado = comandos.find(tecla);

        if (encontrado == comandos.end()) {
            return;
        }

        Comando comando = encontrado->second;

        if (comando == Comando::Salir) {
            salir = true;
            return;
        }

        if (terminada) {
            if (comando == Comando::Reiniciar) {
                nuevaPartida();
            }

            return;
        }

        if (comando == Comando::Izquierda) {
            nave.moverIzquierda();
        } else if (comando == Comando::Derecha) {
            nave.moverDerecha();
        } else if (comando == Comando::Disparar) {
            dispararJugador();
        }
    }

    void avanzarCuadro() {
        if (terminada) {
            return;
        }

        cuadro++;

        for (ProyectilActivo& proyectil : proyectiles) {
            proyectil.entidad->actualizar(cuadro);
        }

        for (std::unique_ptr<Enemigo>& enemigo : enemigos) {
            enemigo->actualizar(cuadro);

            if (enemigo->debeDisparar(cuadro)) {
                Vector2D origen(
                    enemigo->getPosicion().getX(),
                    enemigo->getPosicion().getY() + 1
                );

                agregarProyectil(origen, false);
            }
        }

        revisarColisiones();
        retirarDestruidos();
        revisarEstadoPartida();
    }

    Grilla<char> crearPantalla() const {
        Grilla<char> pantalla(60, 20);

        for (int y = 0; y < 20; y++) {
            for (int x = 0; x < 60; x++) {
                pantalla.at(x, y) = ' ';
            }
        }

        for (int y = 0; y < 20; y++) {
            for (int x = 0; x < 60; x++) {
                int resistencia = bunkeres.at(x, y);

                if (resistencia == 3) {
                    pantalla.at(x, y) = '#';
                } else if (resistencia == 2) {
                    pantalla.at(x, y) = '+';
                } else if (resistencia == 1) {
                    pantalla.at(x, y) = '.';
                }
            }
        }

        for (const std::unique_ptr<Enemigo>& enemigo : enemigos) {
            if (!enemigo->destruida()) {
                Vector2D posicion = enemigo->getPosicion();

                if (dentroDelCampo(posicion)) {
                    const Dibujable& dibujable = *enemigo;
                    pantalla.at(posicion.getX(), posicion.getY()) =
                        dibujable.simbolo();
                }
            }
        }

        for (const ProyectilActivo& proyectil : proyectiles) {
            if (!proyectil.entidad->destruida()) {
                Vector2D posicion = proyectil.entidad->getPosicion();

                if (dentroDelCampo(posicion)) {
                    const Dibujable& dibujable = *proyectil.entidad;
                    pantalla.at(posicion.getX(), posicion.getY()) =
                        dibujable.simbolo();
                }
            }
        }

        if (!nave.destruida()) {
            Vector2D posicion = nave.getPosicion();
            pantalla.at(posicion.getX(), posicion.getY()) = nave.simbolo();
        }

        return pantalla;
    }

    int getCuadro() const {
        return cuadro;
    }

    int getOleada() const {
        return indiceNivel + 1;
    }

    int getVidas() const {
        return nave.getVidas();
    }

    int getPuntos() const {
        return marcador.getActual();
    }

    int cantidadEnemigos() const {
        return static_cast<int>(enemigos.size());
    }

    Vector2D getPosicionNave() const {
        return nave.getPosicion();
    }

    bool estaTerminada() const {
        return terminada;
    }

    bool ganoPartida() const {
        return gano;
    }

    bool quiereSalir() const {
        return salir;
    }

    int partidasTerminadas() const {
        return marcador.partidasTerminadas();
    }

    std::optional<int> mejorPuntaje() const {
        return marcador.mejorPuntaje();
    }

private:
    enum class Comando {
        Izquierda,
        Derecha,
        Disparar,
        Reiniciar,
        Salir
    };

    struct ProyectilActivo {
        std::unique_ptr<Entidad> entidad;
        bool delJugador;
    };

    std::vector<Nivel> niveles;
    int indiceNivel = 0;
    int cuadro = 0;

    NaveJugador nave;
    Marcador marcador;
    Grilla<int> bunkeres;

    std::vector<std::unique_ptr<Enemigo>> enemigos;
    std::vector<ProyectilActivo> proyectiles;

    std::map<char, Comando> comandos;

    bool terminada = false;
    bool gano = false;
    bool salir = false;

    bool dentroDelCampo(Vector2D posicion) const {
        return posicion.getX() >= 0 &&
               posicion.getX() < 60 &&
               posicion.getY() >= 0 &&
               posicion.getY() < 20;
    }

    void dispararJugador() {
        if (!nave.disparar(cuadro)) {
            return;
        }

        Vector2D origen(
            nave.getPosicion().getX(),
            nave.getPosicion().getY() - 1
        );

        agregarProyectil(origen, true);
    }

    void agregarProyectil(Vector2D posicion, bool delJugador) {
        ProyectilActivo proyectil;

        proyectil.entidad =
            std::make_unique<Proyectil>(posicion, delJugador);

        proyectil.delJugador = delJugador;

        proyectiles.push_back(std::move(proyectil));
    }

    void limpiarBunkeres() {
        for (int y = 0; y < 20; y++) {
            for (int x = 0; x < 60; x++) {
                bunkeres.at(x, y) = 0;
            }
        }
    }

    void nuevaPartida() {
        indiceNivel = 0;
        cuadro = 0;

        nave = NaveJugador();
        marcador.reiniciarPartida();

        terminada = false;
        gano = false;
        salir = false;

        cargarOleada();
    }

    void cargarOleada() {
        enemigos.clear();
        proyectiles.clear();
        limpiarBunkeres();

        const std::vector<std::string>& filas =
            niveles[indiceNivel].getFilas();

        for (int y = 0; y < static_cast<int>(filas.size()); y++) {
            for (int x = 0; x < 60; x++) {
                char caracter = filas[y][x];

                if (caracter == '#') {
                    bunkeres.at(x, y) = 3;
                }

                auto enemigo =
                    crearEnemigo(caracter, Vector2D(x, y));

                if (enemigo.has_value()) {
                    enemigos.push_back(std::move(*enemigo));
                }
            }
        }
    }

    std::optional<Enemigo*> buscarEnemigoEn(Vector2D posicion) {
        auto encontrado = std::find_if(
            enemigos.begin(),
            enemigos.end(),
            [posicion](const std::unique_ptr<Enemigo>& enemigo) {
                return !enemigo->destruida() &&
                       enemigo->getPosicion() == posicion;
            }
        );

        if (encontrado == enemigos.end()) {
            return std::nullopt;
        }

        return encontrado->get();
    }

    void revisarColisiones() {
        for (ProyectilActivo& proyectil : proyectiles) {
            if (proyectil.entidad->destruida()) {
                continue;
            }

            Vector2D posicion = proyectil.entidad->getPosicion();

            if (!dentroDelCampo(posicion)) {
                proyectil.entidad->recibirImpacto();
                continue;
            }

            if (bunkeres.at(posicion.getX(), posicion.getY()) > 0) {
                bunkeres.at(posicion.getX(), posicion.getY())--;
                proyectil.entidad->recibirImpacto();
                continue;
            }

            if (proyectil.delJugador) {
                auto enemigo = buscarEnemigoEn(posicion);

                if (enemigo.has_value()) {
                    Enemigo* objetivo = *enemigo;

                    objetivo->recibirImpacto();
                    proyectil.entidad->recibirImpacto();

                    if (objetivo->destruida()) {
                        marcador.sumar(objetivo->puntos());
                    }
                }
            } else if (posicion == nave.getPosicion()) {
                nave.recibirImpacto();
                proyectil.entidad->recibirImpacto();
            }
        }

        for (std::unique_ptr<Enemigo>& enemigo : enemigos) {
            if (enemigo->destruida()) {
                continue;
            }

            Vector2D posicion = enemigo->getPosicion();

            if (!dentroDelCampo(posicion)) {
                continue;
            }

            if (bunkeres.at(posicion.getX(), posicion.getY()) > 0) {
                bunkeres.at(posicion.getX(), posicion.getY()) = 0;
            }

            if (posicion.getY() == 19) {
                while (!nave.destruida()) {
                    nave.recibirImpacto();
                }
            }
        }
    }

    void retirarDestruidos() {
        proyectiles.erase(
            std::remove_if(
                proyectiles.begin(),
                proyectiles.end(),
                [](const ProyectilActivo& proyectil) {
                    return proyectil.entidad->destruida();
                }
            ),
            proyectiles.end()
        );

        enemigos.erase(
            std::remove_if(
                enemigos.begin(),
                enemigos.end(),
                [](const std::unique_ptr<Enemigo>& enemigo) {
                    return enemigo->destruida();
                }
            ),
            enemigos.end()
        );
    }

    void revisarEstadoPartida() {
        if (nave.destruida()) {
            terminarPartida(false);
            return;
        }

        if (!enemigos.empty()) {
            return;
        }

        if (indiceNivel + 1 < static_cast<int>(niveles.size())) {
            indiceNivel++;
            cargarOleada();
            return;
        }

        terminarPartida(true);
    }

    void terminarPartida(bool victoria) {
        terminada = true;
        gano = victoria;
        marcador.terminarPartida();
    }
};