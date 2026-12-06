#pragma once

#include <algorithm>
#include <map>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#include "entidades.h"
#include "grilla.h"
#include "marcador.h"
#include "nivel.h"

class Juego {
private:
    std::vector<std::vector<std::string>> oleadas;
    std::unique_ptr<Nivel> nivel;
    NaveJugador nave;
    std::vector<std::unique_ptr<Proyectil>> proyectiles;
    Marcador marcador;
    std::map<char, char> comandos;
    int oleada;
    int cuadro;
    bool terminada;
    bool ganada;
    bool salir;

    void cargarOleada() {
        nivel = std::make_unique<Nivel>(oleadas[oleada - 1]);
        proyectiles.clear();
    }

    std::optional<std::size_t> enemigoEn(Vector2D posicion) {
        auto& enemigos = nivel->getEnemigos();
        auto it = std::find_if(enemigos.begin(), enemigos.end(), [posicion](const std::unique_ptr<Enemigo>& enemigo) {
            return !enemigo->destruida() && enemigo->posicion() == posicion;
        });
        if (it == enemigos.end()) {
            return std::nullopt;
        }
        return static_cast<std::size_t>(it - enemigos.begin());
    }

    void resolverColisiones() {
        auto& bunkeres = nivel->getBunkeres();
        auto& enemigos = nivel->getEnemigos();
        for (auto& proyectil : proyectiles) {
            Vector2D posicion = proyectil->posicion();
            int x = posicion.getX();
            int y = posicion.getY();
            if (x < 0 || x >= ANCHO_CAMPO || y < 0 || y > FILA_NAVE) {
                proyectil->recibirImpacto();
            } else if (bunkeres.at(x, y) > 0) {
                bunkeres.at(x, y) = bunkeres.at(x, y) - 1;
                proyectil->recibirImpacto();
            } else if (proyectil->esDelJugador()) {
                std::optional<std::size_t> indice = enemigoEn(posicion);
                if (indice.has_value()) {
                    enemigos[*indice]->recibirImpacto();
                    if (enemigos[*indice]->destruida()) {
                        marcador.sumar(enemigos[*indice]->puntos());
                    }
                    proyectil->recibirImpacto();
                }
            } else if (posicion == nave.posicion()) {
                nave.recibirImpacto();
                proyectil->recibirImpacto();
            }
        }
        for (auto& enemigo : enemigos) {
            Vector2D posicion = enemigo->posicion();
            int x = posicion.getX();
            int y = posicion.getY();
            if (x >= 0 && x < ANCHO_CAMPO && y >= 0 && y <= FILA_NAVE) {
                bunkeres.at(x, y) = 0;
            }
            if (y >= FILA_NAVE) {
                nave.recibirImpacto();
                nave.recibirImpacto();
                nave.recibirImpacto();
            }
        }
        std::erase_if(proyectiles, [](const std::unique_ptr<Proyectil>& proyectil) {
            return proyectil->destruida();
        });
        std::erase_if(enemigos, [](const std::unique_ptr<Enemigo>& enemigo) {
            return enemigo->destruida();
        });
    }

public:
    Juego(std::vector<std::vector<std::string>> descripciones) : oleadas(descripciones) {
        if (oleadas.empty()) {
            throw std::invalid_argument("cantidad de oleadas invalida");
        }
        for (const auto& descripcion : oleadas) {
            Nivel validacion(descripcion);
        }
        comandos = {{'a', 'a'}, {'A', 'a'}, {'d', 'd'}, {'D', 'd'},
                    {' ', ' '}, {'r', 'r'}, {'R', 'r'}, {'q', 'q'}, {'Q', 'q'}};
        oleada = 1;
        cuadro = 0;
        terminada = false;
        ganada = false;
        salir = false;
        cargarOleada();
    }

    void aplicarTecla(char tecla) {
        auto comando = comandos.find(tecla);
        if (comando == comandos.end()) {
            return;
        }
        char accion = comando->second;
        if (accion == 'q') {
            salir = true;
        } else if (terminada) {
            if (accion == 'r') {
                reiniciar();
            }
        } else if (accion == 'a') {
            nave.izquierda();
        } else if (accion == 'd') {
            nave.derecha();
        } else if (accion == ' ' && nave.disparar(cuadro)) {
            proyectiles.push_back(std::make_unique<Proyectil>(nave.posicion() + Vector2D(0, -1), true));
        }
    }

    void avanzarCuadro() {
        if (terminada || salir) {
            return;
        }
        cuadro = cuadro + 1;
        for (auto& proyectil : proyectiles) {
            proyectil->avanzar(cuadro);
        }
        for (auto& enemigo : nivel->getEnemigos()) {
            enemigo->avanzar(cuadro);
            if (enemigo->disparaEn(cuadro)) {
                proyectiles.push_back(std::make_unique<Proyectil>(enemigo->posicion() + Vector2D(0, 1), false));
            }
        }
        resolverColisiones();
        if (nave.destruida()) {
            terminada = true;
            marcador.terminar();
        } else if (nivel->getEnemigos().empty()) {
            if (oleada == static_cast<int>(oleadas.size())) {
                terminada = true;
                ganada = true;
                marcador.terminar();
            } else {
                oleada = oleada + 1;
                cargarOleada();
            }
        }
    }

    void reiniciar() {
        nave = NaveJugador();
        marcador.nuevaPartida();
        oleada = 1;
        cuadro = 0;
        terminada = false;
        ganada = false;
        cargarOleada();
    }

    std::vector<std::string> dibujar() {
        Grilla<char> pantalla(ANCHO_CAMPO, FILA_NAVE + 1);
        for (int y = 0; y <= FILA_NAVE; y++) {
            for (int x = 0; x < ANCHO_CAMPO; x++) {
                int resistencia = nivel->getBunkeres().at(x, y);
                pantalla.at(x, y) = resistencia == 3 ? '#' : resistencia == 2 ? '+' : resistencia == 1 ? '.' : ' ';
            }
        }
        for (auto& enemigo : nivel->getEnemigos()) {
            Vector2D posicion = enemigo->posicion();
            if (posicion.getY() >= 0 && posicion.getY() <= FILA_NAVE) {
                pantalla.at(posicion.getX(), posicion.getY()) = enemigo->caracter();
            }
        }
        for (auto& proyectil : proyectiles) {
            Vector2D posicion = proyectil->posicion();
            if (posicion.getX() >= 0 && posicion.getX() < ANCHO_CAMPO && posicion.getY() >= 0 && posicion.getY() <= FILA_NAVE) {
                pantalla.at(posicion.getX(), posicion.getY()) = proyectil->caracter();
            }
        }
        if (!nave.destruida()) {
            pantalla.at(nave.posicion().getX(), FILA_NAVE) = nave.caracter();
        }
        std::vector<std::string> lineas(FILA_NAVE + 1, std::string(ANCHO_CAMPO, ' '));
        for (int y = 0; y <= FILA_NAVE; y++) {
            for (int x = 0; x < ANCHO_CAMPO; x++) {
                lineas[y][x] = pantalla.at(x, y);
            }
        }
        return lineas;
    }

    int getCuadro() { return cuadro; }
    int getOleada() { return oleada; }
    int getVidas() { return nave.vidasRestantes(); }
    int getPuntos() { return marcador.actual(); }
    int getPartidasTerminadas() { return marcador.partidasTerminadas(); }
    std::optional<int> mejorPuntaje() { return marcador.mejor(); }
    bool haTerminado() { return terminada; }
    bool haGanado() { return ganada; }
    bool quiereSalir() { return salir; }
    Vector2D posicionNave() { return nave.posicion(); }
    int enemigosRestantes() { return static_cast<int>(nivel->getEnemigos().size()); }
    int resistenciaBunker(int x, int y) { return nivel->getBunkeres().at(x, y); }
};
