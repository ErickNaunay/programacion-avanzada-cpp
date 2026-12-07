#pragma once

#include <algorithm>
#include <map>
#include <memory>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "constantes.h"
#include "enemigo.h"
#include "fabrica_enemigos.h"
#include "grilla.h"
#include "marcador.h"
#include "nave_jugador.h"
#include "nivel.h"
#include "proyectil.h"

enum class Comando { Izquierda, Derecha, Disparar, Reiniciar, Salir };

enum class EstadoPartida { Jugando, Ganada, Perdida };

class Juego {
public:
    // Valida todas las oleadas antes de la primera partida: si una esta mal,
    // el constructor de Nivel lanza std::invalid_argument.
    explicit Juego(const std::vector<std::vector<std::string>>& descripciones)
        : bunkers(ANCHO_CAMPO, ALTO_CAMPO) {
        if (descripciones.empty()) {
            throw std::invalid_argument("el juego necesita al menos una oleada");
        }
        for (const auto& descripcion : descripciones) {
            niveles.push_back(Nivel(descripcion));
        }
        teclas = {
            {'a', Comando::Izquierda}, {'A', Comando::Izquierda},
            {'d', Comando::Derecha},   {'D', Comando::Derecha},
            {' ', Comando::Disparar},
            {'r', Comando::Reiniciar}, {'R', Comando::Reiniciar},
            {'q', Comando::Salir},     {'Q', Comando::Salir},
        };
        empezarPartida();
    }

    // ---------- Entrada ----------

    // Busca el comando de una tecla. Vacio si la tecla no hace nada.
    std::optional<Comando> comandoDe(char tecla) const {
        auto it = teclas.find(tecla);
        if (it == teclas.end()) {
            return std::nullopt;
        }
        return it->second;
    }

    void aplicarTecla(char tecla) {
        std::optional<Comando> comando = comandoDe(tecla);
        if (!comando.has_value()) {
            return;
        }
        if (*comando == Comando::Salir) {
            salir = true;
            return;
        }
        if (estado != EstadoPartida::Jugando) {
            // Con la partida terminada solo funcionan r y q.
            if (*comando == Comando::Reiniciar) {
                empezarPartida();
            }
            return;
        }
        switch (*comando) {
            case Comando::Izquierda: nave->moverIzquierda(); break;
            case Comando::Derecha:   nave->moverDerecha(); break;
            case Comando::Disparar:
                // El disparo usa el numero del ultimo cuadro completado.
                if (nave->intentarDisparar(cuadro)) {
                    proyectiles.push_back(std::make_unique<Proyectil>(
                        nave->getPosicion() + Vector2D(0, -1), true));
                }
                break;
            default: break;  // Reiniciar en plena partida no hace nada
        }
    }

    // ---------- Un cuadro ----------

    // Pasos 2 a 7 del enunciado. El paso 1 (teclas) lo hace quien llama,
    // con aplicarTecla, y el 8 (dibujar) con dibujar().
    void avanzarCuadro() {
        if (estado != EstadoPartida::Jugando) {
            return;
        }
        cuadro++;

        for (auto& proyectil : proyectiles) {
            proyectil->mover(cuadro);
        }

        // Los disparos nuevos se guardan aparte para no moverlos este cuadro.
        std::vector<std::unique_ptr<Proyectil>> nuevos;
        for (auto& enemigo : enemigos) {
            enemigo->mover(cuadro);
            if (enemigo->disparaEnCuadro(cuadro)) {
                nuevos.push_back(std::make_unique<Proyectil>(
                    enemigo->getPosicion() + Vector2D(0, 1), false));
            }
        }
        for (auto& p : nuevos) {
            proyectiles.push_back(std::move(p));
        }

        revisarColisiones();
        retirarDestruidos();

        if (nave->estaDestruida()) {
            terminarPartida(EstadoPartida::Perdida);
        } else if (enemigos.empty()) {
            if (oleada + 1 < static_cast<int>(niveles.size())) {
                cargarOleada(oleada + 1);
            } else {
                terminarPartida(EstadoPartida::Ganada);
            }
        }
    }

    // ---------- Dibujo ----------

    // Arma el texto completo de un cuadro: encabezado, campo y pie.
    std::string dibujar() const {
        Grilla<char> pantalla(ANCHO_CAMPO, ALTO_CAMPO);
        for (int y = 0; y < ALTO_CAMPO; y++) {
            for (int x = 0; x < ANCHO_CAMPO; x++) {
                pantalla.at(x, y) = simboloBunker(bunkers.at(x, y));
            }
        }
        // Todo se dibuja a traves de sus bases, sin preguntar el tipo.
        for (const auto& enemigo : enemigos) {
            enemigo->dibujar(pantalla);
        }
        for (const auto& proyectil : proyectiles) {
            proyectil->dibujar(pantalla);
        }
        if (!nave->estaDestruida()) {
            nave->dibujar(pantalla);
        }

        std::ostringstream salida;
        std::string borde(ANCHO_CAMPO + 2, '-');
        salida << "Puntos: " << marcador.getPuntos()
               << "   Vidas: " << nave->getVidas()
               << "   Oleada: " << getOleada() << "/" << niveles.size()
               << "          \n";
        salida << borde << "\n";
        for (int y = 0; y < ALTO_CAMPO; y++) {
            salida << ':';
            for (int x = 0; x < ANCHO_CAMPO; x++) {
                salida << pantalla.at(x, y);
            }
            salida << ":\n";
        }
        salida << borde << "\n";
        salida << textoPie() << "\n";
        return salida.str();
    }

    // ---------- Consultas ----------

    int getCuadro() const { return cuadro; }
    int getOleada() const { return oleada + 1; }
    int getCantidadOleadas() const { return static_cast<int>(niveles.size()); }
    EstadoPartida getEstado() const { return estado; }
    bool partidaTerminada() const { return estado != EstadoPartida::Jugando; }
    bool quiereSalir() const { return salir; }
    int getPuntos() const { return marcador.getPuntos(); }
    const Marcador& getMarcador() const { return marcador; }
    int getVidasNave() const { return nave->getVidas(); }
    Vector2D getPosicionNave() const { return nave->getPosicion(); }
    int cantidadEnemigos() const { return static_cast<int>(enemigos.size()); }
    int cantidadProyectiles() const { return static_cast<int>(proyectiles.size()); }
    int resistenciaBunker(int x, int y) const { return bunkers.at(x, y); }

    // El caracter del enemigo en esa celda, o vacio si no hay ninguno.
    std::optional<char> enemigoEn(Vector2D posicion) const {
        std::optional<std::size_t> i = buscarEnemigo(posicion);
        if (!i.has_value()) {
            return std::nullopt;
        }
        return enemigos[*i]->getCaracter();
    }

private:
    // Indice del primer enemigo vivo en esa celda, o vacio si no hay.
    std::optional<std::size_t> buscarEnemigo(Vector2D posicion) const {
        auto it = std::find_if(enemigos.begin(), enemigos.end(),
            [&posicion](const std::unique_ptr<Enemigo>& e) {
                return !e->estaDestruida() && e->getPosicion() == posicion;
            });
        if (it == enemigos.end()) {
            return std::nullopt;
        }
        return static_cast<std::size_t>(it - enemigos.begin());
    }

    static bool dentroDelCampo(Vector2D p) {
        return p.getX() >= 0 && p.getX() < ANCHO_CAMPO &&
               p.getY() >= 0 && p.getY() < ALTO_CAMPO;
    }

    static char simboloBunker(int resistencia) {
        switch (resistencia) {
            case 3: return '#';
            case 2: return '+';
            case 1: return '.';
            default: return ' ';
        }
    }

    void empezarPartida() {
        nave = std::make_unique<NaveJugador>();
        marcador.reiniciar();
        cuadro = 0;
        estado = EstadoPartida::Jugando;
        cargarOleada(0);
    }

    void cargarOleada(int indice) {
        oleada = indice;
        proyectiles.clear();
        enemigos.clear();
        bunkers = Grilla<int>(ANCHO_CAMPO, ALTO_CAMPO);  // asignacion de movimiento

        const Nivel& nivel = niveles[indice];
        for (int y = 0; y < nivel.getAltura(); y++) {
            for (int x = 0; x < ANCHO_CAMPO; x++) {
                char c = nivel.caracterEn(y, x);
                if (c == '#') {
                    bunkers.at(x, y) = 3;
                } else if (esCaracterDeEnemigo(c)) {
                    enemigos.push_back(crearEnemigo(c, Vector2D(x, y)));
                }
            }
        }
    }

    void terminarPartida(EstadoPartida resultado) {
        estado = resultado;
        marcador.terminarPartida();
    }

    void revisarColisiones() {
        for (auto& proyectil : proyectiles) {
            Vector2D p = proyectil->getPosicion();
            if (!dentroDelCampo(p)) {
                proyectil->destruir();
            } else if (bunkers.at(p.getX(), p.getY()) > 0) {
                bunkers.at(p.getX(), p.getY())--;
                proyectil->destruir();
            } else if (proyectil->esDeLaNave()) {
                std::optional<std::size_t> i = buscarEnemigo(p);
                if (i.has_value()) {
                    Enemigo& enemigo = *enemigos[*i];
                    enemigo.recibirImpacto();
                    if (enemigo.estaDestruida()) {
                        marcador.sumar(enemigo.getPuntos());
                    }
                    proyectil->destruir();
                }
            } else if (p == nave->getPosicion()) {
                nave->recibirImpacto();
                proyectil->destruir();
            }
        }

        for (auto& enemigo : enemigos) {
            Vector2D p = enemigo->getPosicion();
            if (dentroDelCampo(p) && bunkers.at(p.getX(), p.getY()) > 0) {
                bunkers.at(p.getX(), p.getY()) = 0;
            }
            if (p.getY() >= FILA_NAVE) {
                nave->destruir();
            }
        }
    }

    // erase + remove_if: remove_if junta al final lo destruido y erase lo
    // borra de una vez. No se borra dentro de un ciclo, asi que ningun
    // iterador queda invalidado mientras se usa.
    void retirarDestruidos() {
        proyectiles.erase(
            std::remove_if(proyectiles.begin(), proyectiles.end(),
                [](const std::unique_ptr<Proyectil>& p) { return p->estaDestruida(); }),
            proyectiles.end());
        enemigos.erase(
            std::remove_if(enemigos.begin(), enemigos.end(),
                [](const std::unique_ptr<Enemigo>& e) { return e->estaDestruida(); }),
            enemigos.end());
    }

    std::string textoPie() const {
        switch (estado) {
            case EstadoPartida::Ganada:
                return "Ganaste con " + std::to_string(marcador.getPuntos()) +
                       " puntos. r: otra partida   q: salir";
            case EstadoPartida::Perdida:
                return "Perdiste con " + std::to_string(marcador.getPuntos()) +
                       " puntos. r: otra partida   q: salir";
            default:
                return "a/d: mover   espacio: disparar   q: salir               ";
        }
    }

    std::vector<Nivel> niveles;
    std::map<char, Comando> teclas;
    std::unique_ptr<NaveJugador> nave;
    std::vector<std::unique_ptr<Enemigo>> enemigos;
    std::vector<std::unique_ptr<Proyectil>> proyectiles;
    Grilla<int> bunkers;
    Marcador marcador;
    int oleada = 0;   // indice en niveles; getOleada() lo muestra desde 1
    int cuadro = 0;   // ultimo cuadro completado
    EstadoPartida estado = EstadoPartida::Jugando;
    bool salir = false;
};
