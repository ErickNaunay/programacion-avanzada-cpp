#pragma once

#include <algorithm>
#include <map>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include <vector>

#include "constantes.h"
#include "grilla.h"
#include "marcador.h"
#include "nave_jugador.h"
#include "nivel.h"
#include "proyectil.h"

enum class Comando { Izquierda, Derecha, Disparar, Reiniciar, Salir };

enum class EstadoPartida { Jugando, Ganada, Perdida };

class Juego {
public:
    Juego(std::vector<std::vector<std::string>> descripciones)
        : bunkeres(ANCHO_CAMPO, ALTO_CAMPO, 0) {
        if (descripciones.empty()) {
            throw std::invalid_argument("el juego necesita al menos una oleada");
        }
        // Se validan todas las oleadas aqui: si una esta mal, Nivel lanza
        // y el Juego nunca se crea.
        for (std::vector<std::string>& descripcion : descripciones) {
            niveles.push_back(Nivel(std::move(descripcion)));
        }
        comandosPorTecla = {
            {'a', Comando::Izquierda}, {'A', Comando::Izquierda},
            {'d', Comando::Derecha},   {'D', Comando::Derecha},
            {' ', Comando::Disparar},
            {'r', Comando::Reiniciar}, {'R', Comando::Reiniciar},
            {'q', Comando::Salir},     {'Q', Comando::Salir},
        };
        salir = false;
        reiniciar();
    }

    // Paso 1 del cuadro: se llama una vez por cada tecla que llego.
    void aplicarTecla(char tecla) {
        std::optional<Comando> comando = traducir(tecla);
        if (!comando.has_value()) {
            return;
        }
        if (comando.value() == Comando::Salir) {
            salir = true;
            return;
        }
        if (estado != EstadoPartida::Jugando) {
            if (comando.value() == Comando::Reiniciar) {
                reiniciar();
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
            case Comando::Disparar: {
                std::optional<Vector2D> salida = nave.disparar(cuadro);
                if (salida.has_value()) {
                    proyectiles.push_back(std::make_unique<Proyectil>(salida.value(), true));
                }
                break;
            }
            case Comando::Reiniciar:
            case Comando::Salir:
                break;
        }
    }

    // Pasos 2 a 7 del cuadro.
    void avanzarCuadro() {
        if (estado != EstadoPartida::Jugando) {
            return;
        }
        cuadro++;

        for (std::unique_ptr<Proyectil>& proyectil : proyectiles) {
            proyectil->mover();
        }

        for (std::unique_ptr<Enemigo>& enemigo : enemigos) {
            enemigo->mover(cuadro);
            if (enemigo->debeDisparar(cuadro)) {
                Vector2D salida = enemigo->getPosicion() + Vector2D(0, 1);
                proyectiles.push_back(std::make_unique<Proyectil>(salida, false));
            }
        }

        resolverColisiones();

        std::erase_if(proyectiles, [](const std::unique_ptr<Proyectil>& proyectil) {
            return proyectil->estaDestruida();
        });
        std::erase_if(enemigos, [](const std::unique_ptr<Enemigo>& enemigo) {
            return enemigo->estaDestruida();
        });

        revisarFinDeOleada();
    }

    // Paso 8 del cuadro.
    void dibujar(Grilla<char>& pantalla) const {
        pantalla.rellenar(' ');
        for (int y = 0; y < ALTO_CAMPO; y++) {
            for (int x = 0; x < ANCHO_CAMPO; x++) {
                pantalla.at(x, y) = simboloDeBunker(bunkeres.at(x, y));
            }
        }
        for (const std::unique_ptr<Proyectil>& proyectil : proyectiles) {
            proyectil->dibujar(pantalla);
        }
        for (const std::unique_ptr<Enemigo>& enemigo : enemigos) {
            enemigo->dibujar(pantalla);
        }
        if (!nave.estaDestruida()) {
            nave.dibujar(pantalla);
        }
    }

    std::optional<Comando> traducir(char tecla) const {
        auto encontrado = comandosPorTecla.find(tecla);
        if (encontrado == comandosPorTecla.end()) {
            return std::nullopt;
        }
        return encontrado->second;
    }

    // Busca un enemigo vivo en esa celda y devuelve su indice en el vector.
    std::optional<int> buscarEnemigoEn(Vector2D posicion) const {
        auto encontrado = std::find_if(enemigos.begin(), enemigos.end(),
            [posicion](const std::unique_ptr<Enemigo>& enemigo) {
                return !enemigo->estaDestruida() && enemigo->getPosicion() == posicion;
            });
        if (encontrado == enemigos.end()) {
            return std::nullopt;
        }
        return static_cast<int>(encontrado - enemigos.begin());
    }

    int getCuadro() const {
        return cuadro;
    }

    int getOleada() const {
        return oleada + 1;
    }

    int cantidadDeOleadas() const {
        return niveles.size();
    }

    EstadoPartida getEstado() const {
        return estado;
    }

    bool partidaTerminada() const {
        return estado != EstadoPartida::Jugando;
    }

    bool quiereSalir() const {
        return salir;
    }

    const NaveJugador& getNave() const {
        return nave;
    }

    const Marcador& getMarcador() const {
        return marcador;
    }

    int cantidadDeEnemigos() const {
        return enemigos.size();
    }

    int cantidadDeProyectiles() const {
        return proyectiles.size();
    }

    int resistenciaDeBunker(int x, int y) const {
        return bunkeres.at(x, y);
    }

private:
    std::vector<Nivel> niveles;
    std::map<char, Comando> comandosPorTecla;
    std::vector<std::unique_ptr<Enemigo>> enemigos;
    std::vector<std::unique_ptr<Proyectil>> proyectiles;
    Grilla<int> bunkeres;
    NaveJugador nave;
    Marcador marcador;
    EstadoPartida estado;
    int oleada;
    int cuadro;
    bool salir;

    void reiniciar() {
        oleada = 0;
        cuadro = 0;
        estado = EstadoPartida::Jugando;
        nave.reiniciar();
        marcador.reiniciar();
        cargarOleada();
    }

    void cargarOleada() {
        proyectiles.clear();
        enemigos = niveles[oleada].crearEnemigos();
        bunkeres = niveles[oleada].crearBunkeres();
    }

    void resolverColisiones() {
        for (std::unique_ptr<Proyectil>& proyectil : proyectiles) {
            Vector2D posicion = proyectil->getPosicion();
            if (!bunkeres.contiene(posicion.x, posicion.y)) {
                proyectil->recibirImpacto();
                continue;
            }
            int& resistencia = bunkeres.at(posicion.x, posicion.y);
            if (resistencia > 0) {
                resistencia--;
                proyectil->recibirImpacto();
                continue;
            }
            if (proyectil->esDeLaNave()) {
                std::optional<int> indice = buscarEnemigoEn(posicion);
                if (indice.has_value()) {
                    Enemigo& enemigo = *enemigos[indice.value()];
                    enemigo.recibirImpacto();
                    if (enemigo.estaDestruida()) {
                        marcador.sumar(enemigo.puntos());
                    }
                    proyectil->recibirImpacto();
                }
            } else if (posicion == nave.getPosicion()) {
                nave.recibirImpacto();
                proyectil->recibirImpacto();
            }
        }

        for (const std::unique_ptr<Enemigo>& enemigo : enemigos) {
            if (enemigo->estaDestruida()) {
                continue;
            }
            Vector2D posicion = enemigo->getPosicion();
            if (bunkeres.contiene(posicion.x, posicion.y)) {
                bunkeres.at(posicion.x, posicion.y) = 0;
            }
            if (posicion.y >= FILA_NAVE) {
                nave.destruir();
            }
        }
    }

    void revisarFinDeOleada() {
        if (nave.estaDestruida()) {
            terminarPartida(EstadoPartida::Perdida);
            return;
        }
        if (enemigos.empty()) {
            if (oleada + 1 == cantidadDeOleadas()) {
                terminarPartida(EstadoPartida::Ganada);
            } else {
                oleada++;
                cargarOleada();
            }
        }
    }

    void terminarPartida(EstadoPartida resultado) {
        estado = resultado;
        marcador.terminarPartida();
    }

    static char simboloDeBunker(int resistencia) {
        if (resistencia == 3) {
            return '#';
        }
        if (resistencia == 2) {
            return '+';
        }
        if (resistencia == 1) {
            return '.';
        }
        return ' ';
    }
};
