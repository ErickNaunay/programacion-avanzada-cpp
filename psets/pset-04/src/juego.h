#pragma once

#include <algorithm>
#include <cctype>
#include <functional>
#include <map>
#include <memory>
#include <optional>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

#include "enemigos.h"
#include "grilla.h"
#include "jugador_y_proyectil.h"
#include "marcador.h"
#include "nivel.h"

enum class EstadoPartida {
    EnCurso,
    Ganada,
    Perdida
};

class Juego {
private:
    std::vector<Nivel> oleadas_;
    size_t indiceOleada_ = 0;
    int cuadro_ = 0;
    EstadoPartida estado_ = EstadoPartida::EnCurso;

    NaveJugador nave_;
    Grilla<int> bunkeres_;
    Grilla<char> pantalla_;
    Marcador marcador_;

    std::vector<std::unique_ptr<Enemigo>> enemigos_;
    std::vector<std::unique_ptr<Proyectil>> proyectiles_;
    std::map<char, std::function<void()>> comandos_;

    std::unique_ptr<Enemigo> crearEnemigo(char simbolo, Vector2D pos) const {
        switch (simbolo) {
            case 'W': return std::make_unique<EnemigoRaso>(pos);
            case 'M': return std::make_unique<EnemigoZigzag>(pos);
            case 'N': return std::make_unique<Nodriza>(pos);
            case 'V': return std::make_unique<EnemigoInterceptor>(pos);
            default: return nullptr;
        }
    }

    void configurarComandos() {
        comandos_['a'] = [this]() {
            if (estado_ == EstadoPartida::EnCurso) {
                nave_.moverIzquierda();
            }
        };
        comandos_['d'] = [this]() {
            if (estado_ == EstadoPartida::EnCurso) {
                nave_.moverDerecha();
            }
        };
        comandos_[' '] = [this]() {
            if (estado_ == EstadoPartida::EnCurso && nave_.intentarDisparar(cuadro_)) {
                Vector2D origen = nave_.posicion() + Vector2D(0, -1);
                proyectiles_.push_back(std::make_unique<Proyectil>(origen, true));
            }
        };
        comandos_['r'] = [this]() {
            if (estado_ != EstadoPartida::EnCurso) {
                reiniciarPartida();
            }
        };
    }

    void cargarOleada(size_t indice) {
        enemigos_.clear();
        proyectiles_.clear();
        for (int y = 0; y < 20; y++) {
            for (int x = 0; x < 60; x++) {
                bunkeres_.at(x, y) = 0;
            }
        }

        const auto& filas = oleadas_[indice].filas();
        for (int y = 0; y < static_cast<int>(filas.size()); y++) {
            for (int x = 0; x < 60; x++) {
                char c = filas[y][x];
                if (c == '#') {
                    bunkeres_.at(x, y) = 3;
                } else if (c != ' ') {
                    auto enemigo = crearEnemigo(c, Vector2D(x, y));
                    if (enemigo) {
                        enemigos_.push_back(std::move(enemigo));
                    }
                }
            }
        }
        nave_.reiniciarArmaParaOleada();
    }

    void resolverColisiones() {
        for (auto& proj : proyectiles_) {
            if (!proj->estaViva()) {
                continue;
            }
            Vector2D p = proj->posicion();
            if (p.x < 0 || p.x >= 60 || p.y < 0 || p.y >= 20) {
                proj->recibirImpacto();
                continue;
            }
            if (bunkeres_.at(p.x, p.y) > 0) {
                bunkeres_.at(p.x, p.y) -= 1;
                proj->recibirImpacto();
                continue;
            }
            if (proj->esDeJugador()) {
                auto it = std::find_if(enemigos_.begin(), enemigos_.end(),
                    [&p](const std::unique_ptr<Enemigo>& e) {
                        return e->estaViva() && e->posicion() == p;
                    });
                if (it != enemigos_.end()) {
                    (*it)->recibirImpacto();
                    proj->recibirImpacto();
                    if (!(*it)->estaViva()) {
                        marcador_.sumar((*it)->puntos());
                    }
                }
            } else {
                if (nave_.estaViva() && nave_.posicion() == p) {
                    nave_.recibirImpacto();
                    proj->recibirImpacto();
                }
            }
        }

        for (const auto& enemigo : enemigos_) {
            if (!enemigo->estaViva()) {
                continue;
            }
            Vector2D p = enemigo->posicion();
            if (p.x >= 0 && p.x < 60 && p.y >= 0 && p.y < 20) {
                if (bunkeres_.at(p.x, p.y) > 0) {
                    bunkeres_.at(p.x, p.y) = 0;
                }
            }
            if (p.y >= 19) {
                while (nave_.estaViva()) {
                    nave_.recibirImpacto();
                }
            }
        }
    }

    void limpiarDestruidos() {
        std::erase_if(proyectiles_, [](const std::unique_ptr<Proyectil>& p) {
            return !p->estaViva();
        });
        std::erase_if(enemigos_, [](const std::unique_ptr<Enemigo>& e) {
            return !e->estaViva();
        });
    }

    void actualizarPantalla() {
        for (int y = 0; y < 20; y++) {
            for (int x = 0; x < 60; x++) {
                int res = bunkeres_.at(x, y);
                if (res == 3) {
                    pantalla_.at(x, y) = '#';
                } else if (res == 2) {
                    pantalla_.at(x, y) = '+';
                } else if (res == 1) {
                    pantalla_.at(x, y) = '.';
                } else {
                    pantalla_.at(x, y) = ' ';
                }
            }
        }

        for (const auto& enemigo : enemigos_) {
            enemigo->dibujar(pantalla_);
        }
        for (const auto& proj : proyectiles_) {
            proj->dibujar(pantalla_);
        }
        nave_.dibujar(pantalla_);
    }

public:
    explicit Juego(std::vector<Nivel> oleadas)
        : oleadas_(std::move(oleadas)),
          bunkeres_(60, 20, 0),
          pantalla_(60, 20, ' ') {
        if (oleadas_.empty()) {
            throw std::invalid_argument("Se requiere al menos una oleada");
        }
        configurarComandos();
        cargarOleada(0);
        actualizarPantalla();
    }

    void aplicarTecla(char tecla) {
        char normalizada = static_cast<char>(std::tolower(static_cast<unsigned char>(tecla)));
        auto it = comandos_.find(normalizada);
        if (it != comandos_.end()) {
            it->second();
        }
    }

    void reiniciarPartida() {
        indiceOleada_ = 0;
        cuadro_ = 0;
        estado_ = EstadoPartida::EnCurso;
        nave_.reiniciarPosicionYVidas();
        marcador_.reiniciarActual();
        cargarOleada(0);
        actualizarPantalla();
    }

    void avanzarCuadro() {
        if (estado_ != EstadoPartida::EnCurso) {
            actualizarPantalla();
            return;
        }

        cuadro_++;

        for (auto& proj : proyectiles_) {
            proj->actualizar(cuadro_);
        }

        std::vector<std::unique_ptr<Proyectil>> nuevosDisparos;
        for (auto& enemigo : enemigos_) {
            enemigo->actualizar(cuadro_);
            if (enemigo->estaViva() && enemigo->debeDisparar(cuadro_)) {
                Vector2D origen = enemigo->posicion() + Vector2D(0, 1);
                if (origen.y < 20) {
                    nuevosDisparos.push_back(std::make_unique<Proyectil>(origen, false));
                }
            }
        }
        for (auto& disparo : nuevosDisparos) {
            proyectiles_.push_back(std::move(disparo));
        }

        resolverColisiones();
        limpiarDestruidos();

        if (!nave_.estaViva()) {
            estado_ = EstadoPartida::Perdida;
            marcador_.registrarPartidaTerminada();
        } else if (enemigos_.empty()) {
            if (indiceOleada_ + 1 < oleadas_.size()) {
                indiceOleada_++;
                cargarOleada(indiceOleada_);
            } else {
                estado_ = EstadoPartida::Ganada;
                marcador_.registrarPartidaTerminada();
            }
        }

        actualizarPantalla();
    }

    std::string renderizar() const {
        std::ostringstream out;
        out << "Puntos: " << marcador_.puntaje()
            << " | Vidas: " << nave_.vidas()
            << " | Oleada: " << (indiceOleada_ + 1) << "/" << oleadas_.size() << "\n";
        out << "+" << std::string(60, '-') << "+\n";
        for (int y = 0; y < 20; y++) {
            out << "|";
            for (int x = 0; x < 60; x++) {
                out << pantalla_.at(x, y);
            }
            out << "|\n";
        }
        out << "+" << std::string(60, '-') << "+\n";
        if (estado_ == EstadoPartida::EnCurso) {
            out << "Controles: [A/D] Mover | [Espacio] Disparar | [Q] Salir\n";
        } else if (estado_ == EstadoPartida::Ganada) {
            out << "VICTORIA! Presiona [R] para jugar de nuevo o [Q] para salir\n";
        } else {
            out << "DERROTA! Presiona [R] para jugar de nuevo o [Q] para salir\n";
        }
        return out.str();
    }

    int cuadro() const { return cuadro_; }
    int oleadaActual() const { return static_cast<int>(indiceOleada_ + 1); }
    EstadoPartida estado() const { return estado_; }
    const NaveJugador& nave() const { return nave_; }
    const Marcador& marcador() const { return marcador_; }
    const Grilla<char>& pantalla() const { return pantalla_; }
    const Grilla<int>& bunkeres() const { return bunkeres_; }
    size_t cantidadEnemigos() const { return enemigos_.size(); }
    size_t cantidadProyectiles() const { return proyectiles_.size(); }

    static std::vector<Nivel> crearOleadasPorDefecto() {
        auto filaVacia = []() { return std::string(60, ' '); };

        std::vector<std::string> o1(17, filaVacia());
        for (int x = 10; x <= 46; x += 4) {
            o1[1][x] = 'W';
            o1[3][x] = 'W';
        }
        for (int b : {12, 28, 44}) {
            for (int dx = 0; dx < 4; dx++) {
                o1[15][b + dx] = '#';
                o1[16][b + dx] = '#';
            }
        }

        std::vector<std::string> o2(17, filaVacia());
        for (int x = 12; x <= 44; x += 4) {
            o2[1][x] = 'V';
            o2[3][x] = 'M';
            o2[5][x] = 'W';
        }
        for (int b : {12, 28, 44}) {
            for (int dx = 0; dx < 4; dx++) {
                o2[15][b + dx] = '#';
            }
        }

        std::vector<std::string> o3(17, filaVacia());
        o3[0][15] = 'N';
        o3[0][40] = 'N';
        for (int x = 10; x <= 46; x += 6) {
            o3[2][x] = 'V';
            o3[4][x] = 'M';
        }
        for (int b : {14, 42}) {
            for (int dx = 0; dx < 4; dx++) {
                o3[15][b + dx] = '#';
            }
        }

        std::vector<Nivel> resultado;
        resultado.emplace_back(std::move(o1));
        resultado.emplace_back(std::move(o2));
        resultado.emplace_back(std::move(o3));
        return resultado;
    }
};