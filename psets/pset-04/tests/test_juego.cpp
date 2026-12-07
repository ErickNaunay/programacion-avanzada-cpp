#include <gtest/gtest.h>

#include <stdexcept>
#include <vector>
#include <string>
#include <memory>
#include <algorithm>
#include <numeric>
#include <thread>

#include "../src/arma.h"
#include "../src/proyectil.h"
#include "../src/nave_jugador.h"
#include "../src/marcador.h"
#include "../src/enemigo.h"
#include "../src/nivel.h"
#include "../src/oleadas.h"
#include "../src/juego.h"
#include "../src/cola_de_comandos.h"


// ========================================
// PRUEBAS DE ARMA
// ========================================

TEST(ArmaTest, CadenciaInicial) {
    Arma arma;

    EXPECT_EQ(arma.getCadencia(), 5);
}

TEST(ArmaTest, PrimerDisparo) {
    Arma arma;

    EXPECT_TRUE(arma.puedeDisparar(0));
    EXPECT_TRUE(arma.disparar(0));
}

TEST(ArmaTest, CadenciaDeDisparo) {
    Arma arma(5);

    EXPECT_TRUE(arma.disparar(10));

    for (int c = 11; c < 15; c++) {
        EXPECT_FALSE(arma.disparar(c));
    }

    EXPECT_TRUE(arma.disparar(15));
}

TEST(ArmaTest, DisparoRepetido) {
    Arma arma;

    EXPECT_TRUE(arma.disparar(0));
    EXPECT_FALSE(arma.disparar(0));
}

TEST(ArmaTest, ConstructorInvalido) {
    EXPECT_THROW(
        Arma(0), std::invalid_argument);

    EXPECT_THROW(
        Arma(-1), std::invalid_argument);
}

TEST(ArmaTest, CadenciaInvalida) {
    Arma arma(5);

    EXPECT_THROW(
        arma.setCadencia(0),
        std::invalid_argument);

    EXPECT_THROW(
        arma.setCadencia(-3),
        std::invalid_argument);

    EXPECT_EQ(arma.getCadencia(), 5);
}

TEST(ArmaTest, CambiarCadencia) {
    Arma arma(5);

    EXPECT_TRUE(arma.disparar(0));

    arma.setCadencia(3);

    EXPECT_EQ(arma.getCadencia(), 3);

    EXPECT_FALSE(arma.disparar(2));
    EXPECT_TRUE(arma.disparar(3));
}

TEST(ArmaTest, Reiniciar) {
    Arma arma;

    EXPECT_TRUE(arma.disparar(10));

    arma.reiniciar();

    EXPECT_TRUE(arma.disparar(0));
}


// ========================================
// PRUEBAS DE PROYECTIL
// ========================================

TEST(ProyectilTest, EstadoInicialJugador) {
    Proyectil p(Vector2D(30, 18), true);

    EXPECT_TRUE(p.esDelJugador());
    EXPECT_EQ(p.getSimbolo(), '|');
    EXPECT_EQ(p.getVidas(), 1);

    EXPECT_EQ(p.getPosicion(),
              Vector2D(30, 18));

    EXPECT_FALSE(p.estaDestruida());
}

TEST(ProyectilTest, EstadoInicialEnemigo) {
    Proyectil p(Vector2D(10, 5), false);

    EXPECT_FALSE(p.esDelJugador());
    EXPECT_EQ(p.getSimbolo(), '!');
    EXPECT_EQ(p.getVidas(), 1);

    EXPECT_EQ(p.getPosicion(),
              Vector2D(10, 5));
}

TEST(ProyectilTest, MovimientoJugador) {
    Proyectil p(Vector2D(30, 18), true);

    p.mover();

    EXPECT_EQ(p.getPosicion(),
              Vector2D(30, 17));

    p.mover();

    EXPECT_EQ(p.getPosicion(),
              Vector2D(30, 16));
}

TEST(ProyectilTest, MovimientoEnemigo) {
    Proyectil p(Vector2D(10, 5), false);

    p.mover();

    EXPECT_EQ(p.getPosicion(),
              Vector2D(10, 6));
}

TEST(ProyectilTest, BordeSuperior) {
    Proyectil p(Vector2D(30, 0), true);

    EXPECT_FALSE(p.fueraDelCampo(60, 20));

    p.mover();

    EXPECT_TRUE(p.fueraDelCampo(60, 20));
}

TEST(ProyectilTest, BordeInferior) {
    Proyectil p(Vector2D(10, 19), false);

    EXPECT_FALSE(p.fueraDelCampo(60, 20));

    p.mover();

    EXPECT_TRUE(p.fueraDelCampo(60, 20));
}

TEST(ProyectilTest, Destruccion) {
    Proyectil p(Vector2D(30, 10), true);

    p.recibirImpacto();

    EXPECT_TRUE(p.estaDestruida());
    EXPECT_EQ(p.getVidas(), 0);

    p.mover();

    EXPECT_EQ(p.getPosicion(),
              Vector2D(30, 10));
}

TEST(ProyectilTest, Dibujar) {
    Grilla<char> pantalla(60, 20);

    Proyectil jugador(Vector2D(30, 18), true);
    Proyectil enemigo(Vector2D(10, 5), false);

    jugador.dibujar(pantalla);
    enemigo.dibujar(pantalla);

    EXPECT_EQ(pantalla.at(30, 18), '|');
    EXPECT_EQ(pantalla.at(10, 5), '!');
}


// ========================================
// PRUEBAS DE NAVE JUGADOR
// ========================================

TEST(NaveJugadorTest, EstadoInicial) {
    NaveJugador nave;

    EXPECT_EQ(nave.getPosicion(),
              Vector2D(30, 19));

    EXPECT_EQ(nave.getVidas(), 3);
    EXPECT_EQ(nave.getSimbolo(), 'A');

    EXPECT_EQ(
        nave.getArma().getCadencia(), 5);
}

TEST(NaveJugadorTest, MovimientoIzquierda) {
    NaveJugador nave;

    nave.moverIzquierda();

    EXPECT_EQ(nave.getPosicion(),
              Vector2D(29, 19));
}

TEST(NaveJugadorTest, MovimientoDerecha) {
    NaveJugador nave;

    nave.moverDerecha();

    EXPECT_EQ(nave.getPosicion(),
              Vector2D(31, 19));
}

TEST(NaveJugadorTest, LimiteIzquierdo) {
    NaveJugador nave;

    for (int i = 0; i < 100; i++) {
        nave.moverIzquierda();
    }

    EXPECT_EQ(nave.getPosicion(),
              Vector2D(0, 19));
}

TEST(NaveJugadorTest, LimiteDerecho) {
    NaveJugador nave;

    for (int i = 0; i < 100; i++) {
        nave.moverDerecha();
    }

    EXPECT_EQ(nave.getPosicion(),
              Vector2D(59, 19));
}

TEST(NaveJugadorTest, PrimerDisparo) {
    NaveJugador nave;

    auto p = nave.disparar(0);

    ASSERT_TRUE(p.has_value());

    EXPECT_EQ(p->getPosicion(),
              Vector2D(30, 18));

    EXPECT_TRUE(p->esDelJugador());
}

TEST(NaveJugadorTest, DisparoConMovimiento) {
    NaveJugador nave;

    nave.moverIzquierda();
    nave.moverIzquierda();

    auto p = nave.disparar(0);

    ASSERT_TRUE(p.has_value());

    EXPECT_EQ(p->getPosicion(),
              Vector2D(28, 18));
}

TEST(NaveJugadorTest, Cadencia) {
    NaveJugador nave;

    EXPECT_TRUE(
        nave.disparar(0).has_value());

    for (int c = 0; c < 5; c++) {
        EXPECT_FALSE(
            nave.disparar(c).has_value());
    }

    EXPECT_TRUE(
        nave.disparar(5).has_value());
}

TEST(NaveJugadorTest, RecibirImpactos) {
    NaveJugador nave;

    nave.recibirImpacto();
    EXPECT_EQ(nave.getVidas(), 2);

    nave.recibirImpacto();
    EXPECT_EQ(nave.getVidas(), 1);

    nave.recibirImpacto();
    EXPECT_EQ(nave.getVidas(), 0);

    EXPECT_TRUE(nave.estaDestruida());

    EXPECT_FALSE(
        nave.disparar(10).has_value());

    nave.moverIzquierda();
    nave.moverDerecha();

    EXPECT_EQ(nave.getPosicion(),
              Vector2D(30, 19));
}

TEST(NaveJugadorTest, Dibujar) {
    NaveJugador nave;

    Grilla<char> pantalla(60, 20);

    nave.dibujar(pantalla);

    EXPECT_EQ(pantalla.at(30, 19), 'A');
}


// ========================================
// PRUEBAS DE MARCADOR
// ========================================

TEST(MarcadorTest, EstadoInicial) {
    Marcador m;

    EXPECT_EQ(m.getPuntos(), 0);

    EXPECT_EQ(m.partidasTerminadas(), 0u);

    EXPECT_FALSE(
        m.mejorPuntaje().has_value());
}

TEST(MarcadorTest, SumarPuntos) {
    Marcador m;

    m.sumarPuntos(10);
    m.sumarPuntos(20);
    m.sumarPuntos(100);

    EXPECT_EQ(m.getPuntos(), 130);
}

TEST(MarcadorTest, SumarCero) {
    Marcador m;

    m.sumarPuntos(100);
    m.sumarPuntos(0);

    EXPECT_EQ(m.getPuntos(), 100);
}

TEST(MarcadorTest, PuntosNegativos) {
    Marcador m;

    m.sumarPuntos(100);

    EXPECT_THROW(
        m.sumarPuntos(-20),
        std::invalid_argument);

    EXPECT_EQ(m.getPuntos(), 100);
}

TEST(MarcadorTest, TerminarPartida) {
    Marcador m;

    m.sumarPuntos(120);
    m.terminarPartida();

    ASSERT_EQ(m.getHistorial().size(), 1u);

    EXPECT_EQ(m.getHistorial()[0], 120);
    EXPECT_EQ(m.getPuntos(), 120);
}

TEST(MarcadorTest, ReiniciarPartida) {
    Marcador m;

    m.sumarPuntos(120);
    m.terminarPartida();
    m.reiniciar();

    EXPECT_EQ(m.getPuntos(), 0);
    EXPECT_EQ(m.partidasTerminadas(), 1u);
}

TEST(MarcadorTest, PartidaNoTerminada) {
    Marcador m;

    m.sumarPuntos(500);

    EXPECT_FALSE(
        m.mejorPuntaje().has_value());
}

TEST(MarcadorTest, MejorPuntaje) {
    Marcador m;

    for (int puntos : {120, 460, 290}) {

        m.sumarPuntos(puntos);
        m.terminarPartida();
        m.reiniciar();
    }

    auto mejor = m.mejorPuntaje();

    ASSERT_TRUE(mejor.has_value());

    EXPECT_EQ(mejor.value(), 460);
}

TEST(MarcadorTest, PartidaConCero) {
    Marcador m;

    m.terminarPartida();

    auto mejor = m.mejorPuntaje();

    ASSERT_TRUE(mejor.has_value());

    EXPECT_EQ(mejor.value(), 0);
}

TEST(MarcadorTest, Historial) {
    Marcador m;

    for (int puntos : {100, 200, 300}) {

        m.sumarPuntos(puntos);
        m.terminarPartida();
        m.reiniciar();
    }

    m.sumarPuntos(1000);

    EXPECT_EQ(
        m.getHistorial(),
        (std::vector<int>{100, 200, 300}));

    ASSERT_TRUE(
        m.mejorPuntaje().has_value());

    EXPECT_EQ(m.mejorPuntaje().value(), 300);
}


// ========================================
// PRUEBAS DEL CENTINELA
// ========================================

TEST(EnemigoCentinelaTest, EstadoInicial) {
    EnemigoCentinela e(Vector2D(30, 2));

    EXPECT_EQ(e.getVidas(), 2);
    EXPECT_EQ(e.getPuntos(), 50);
    EXPECT_EQ(e.getSimbolo(), 'C');

    EXPECT_EQ(e.getPosicion(),
              Vector2D(30, 2));
}

TEST(EnemigoCentinelaTest, Movimiento) {
    EnemigoCentinela e(Vector2D(30, 2));

    e.mover(29, 60);

    EXPECT_EQ(e.getPosicion(),
              Vector2D(30, 2));

    e.mover(30, 60);

    EXPECT_EQ(e.getPosicion(),
              Vector2D(30, 3));
}

TEST(EnemigoCentinelaTest, MovimientoVertical) {
    EnemigoCentinela e(Vector2D(15, 2));

    for (int c = 1; c <= 120; c++) {
        e.mover(c, 60);
    }

    EXPECT_EQ(e.getPosicion(),
              Vector2D(15, 6));
}

TEST(EnemigoCentinelaTest, Bordes) {
    EnemigoCentinela a(Vector2D(0, 2));
    EnemigoCentinela b(Vector2D(59, 2));

    a.mover(30, 60);
    b.mover(30, 60);

    EXPECT_EQ(a.getPosicion(),
              Vector2D(0, 3));

    EXPECT_EQ(b.getPosicion(),
              Vector2D(59, 3));
}

TEST(EnemigoCentinelaTest, Disparos) {
    EnemigoCentinela e(Vector2D(30, 2));

    EXPECT_FALSE(e.debeDisparar(24));
    EXPECT_TRUE(e.debeDisparar(25));
    EXPECT_FALSE(e.debeDisparar(26));
    EXPECT_TRUE(e.debeDisparar(50));
}

TEST(EnemigoCentinelaTest, Impactos) {
    EnemigoCentinela e(Vector2D(30, 2));

    e.recibirImpacto();

    EXPECT_EQ(e.getVidas(), 1);
    EXPECT_FALSE(e.estaDestruida());

    e.recibirImpacto();

    EXPECT_TRUE(e.estaDestruida());
}

TEST(EnemigoCentinelaTest, Dibujar) {
    EnemigoCentinela e(Vector2D(30, 2));

    Grilla<char> pantalla(60, 20);

    e.dibujar(pantalla);

    EXPECT_EQ(pantalla.at(30, 2), 'C');
}

TEST(EnemigoCentinelaTest, FilaInferior) {
    EnemigoCentinela e(Vector2D(30, 17));

    e.mover(30, 60);
    e.mover(60, 60);

    EXPECT_EQ(e.getPosicion(),
              Vector2D(30, 19));
}

TEST(EnemigoCentinelaTest, CreacionDesdeNivel) {
    std::vector<std::string> filas(
        1, std::string(60, ' '));

    filas[0][30] = 'C';

    Nivel nivel(filas);

    ASSERT_EQ(
        nivel.getEnemigos().size(), 1u);

    EXPECT_EQ(
        nivel.getEnemigos()[0]->getSimbolo(),
        'C');
}

TEST(EnemigoCentinelaTest, Polimorfismo) {
    std::unique_ptr<Enemigo> e =
        std::make_unique<EnemigoCentinela>(
            Vector2D(30, 2));

    e->mover(30, 60);

    EXPECT_EQ(e->getPosicion(),
              Vector2D(30, 3));

    EXPECT_EQ(e->getPuntos(), 50);
}


// ========================================
// PRUEBAS DE OLEADAS
// ========================================

TEST(OleadasTest, Cantidad) {
    EXPECT_EQ(crearOleadas().size(), 3u);
}

TEST(OleadasTest, Dimensiones) {
    for (const auto& oleada : crearOleadas()) {

        EXPECT_GE(oleada.size(), 1u);
        EXPECT_LE(oleada.size(), 18u);

        for (const auto& fila : oleada) {
            EXPECT_EQ(fila.size(), 60u);
        }
    }
}

TEST(OleadasTest, NivelesValidos) {
    for (const auto& oleada : crearOleadas()) {

        EXPECT_NO_THROW({
            Nivel nivel(oleada);
        });
    }
}

TEST(OleadasTest, CantidadEnemigos) {
    auto oleadas = crearOleadas();

    ASSERT_EQ(oleadas.size(), 3u);

    Nivel n1(oleadas[0]);
    Nivel n2(oleadas[1]);
    Nivel n3(oleadas[2]);

    EXPECT_EQ(n1.getEnemigos().size(), 9u);
    EXPECT_EQ(n2.getEnemigos().size(), 14u);
    EXPECT_EQ(n3.getEnemigos().size(), 19u);
}

TEST(OleadasTest, CentinelaPresente) {
    bool encontrado = false;

    for (const auto& oleada : crearOleadas()) {

        Nivel nivel(oleada);

        const auto& enemigos =
            nivel.getEnemigos();

        encontrado = encontrado ||
            std::any_of(
                enemigos.begin(),
                enemigos.end(),
                [](const auto& e) {
                    return e->getSimbolo() == 'C';
                });
    }

    EXPECT_TRUE(encontrado);
}

TEST(OleadasTest, Bunkeres) {
    std::vector<int> cantidades;

    for (const auto& oleada : crearOleadas()) {

        Nivel nivel(oleada);

        int cantidad = 0;

        for (int y = 0; y < 20; y++) {
            for (int x = 0; x < 60; x++) {

                int resistencia =
                    nivel.getBunkeres().at(x, y);

                EXPECT_TRUE(
                    resistencia == 0 ||
                    resistencia == 3);

                if (resistencia == 3) {
                    cantidad++;
                }
            }
        }

        cantidades.push_back(cantidad);
    }

    EXPECT_EQ(
        cantidades,
        (std::vector<int>{42, 42, 28}));
}

TEST(OleadasTest, PuntajeTotal) {
    int total = 0;

    for (const auto& oleada : crearOleadas()) {

        Nivel nivel(oleada);

        const auto& enemigos =
            nivel.getEnemigos();

        total += std::accumulate(
            enemigos.begin(),
            enemigos.end(),
            0,
            [](int suma, const auto& e) {
                return suma + e->getPuntos();
            });
    }

    EXPECT_EQ(total, 1230);
}

TEST(OleadasTest, Independencia) {
    auto a = crearOleadas();
    auto b = crearOleadas();

    EXPECT_EQ(a, b);

    a[0][0][12] = ' ';

    EXPECT_EQ(b[0][0][12], 'W');
}


// ========================================
// FUNCIONES AUXILIARES PARA JUEGO
// ========================================

static std::vector<std::string>
nivelVacio() {

    return std::vector<std::string>(
        18, std::string(60, ' '));
}

static void avanzar(Juego& juego, int cantidad) {

    for (int i = 0; i < cantidad; i++) {
        juego.avanzarCuadro();
    }
}


// ========================================
// PRUEBAS DE JUEGO
// ========================================

TEST(JuegoTest, EstadoInicial) {
    Juego juego;

    EXPECT_EQ(juego.getCuadro(), 0);
    EXPECT_EQ(juego.getOleadaActual(), 1u);
    EXPECT_EQ(juego.getCantidadOleadas(), 3u);

    EXPECT_EQ(
        juego.getEstado(),
        EstadoJuego::EnCurso);

    EXPECT_EQ(
        juego.getNave().getPosicion(),
        Vector2D(30, 19));

    EXPECT_EQ(juego.getNave().getVidas(), 3);

    EXPECT_EQ(
        juego.getMarcador().getPuntos(), 0);

    EXPECT_FALSE(juego.debeSalir());
}

TEST(JuegoTest, MovimientoPorTeclas) {
    Juego juego;

    juego.aplicarTecla('a');
    juego.aplicarTecla('A');

    EXPECT_EQ(
        juego.getNave().getPosicion(),
        Vector2D(28, 19));

    juego.aplicarTecla('D');

    EXPECT_EQ(
        juego.getNave().getPosicion(),
        Vector2D(29, 19));
}

TEST(JuegoTest, TeclaDesconocida) {
    Juego juego;

    juego.aplicarTecla('z');

    EXPECT_EQ(
        juego.getNave().getPosicion(),
        Vector2D(30, 19));

    EXPECT_EQ(
        juego.cantidadProyectiles(), 0u);
}

TEST(JuegoTest, ContadorCuadros) {
    Juego juego;

    avanzar(juego, 5);

    EXPECT_EQ(juego.getCuadro(), 5);
}

TEST(JuegoTest, DisparoYCadencia) {
    Juego juego;

    juego.aplicarTecla(' ');
    juego.aplicarTecla(' ');

    EXPECT_EQ(
        juego.cantidadProyectiles(), 1u);

    avanzar(juego, 5);

    juego.aplicarTecla(' ');

    EXPECT_EQ(
        juego.cantidadProyectiles(), 2u);
}

TEST(JuegoTest, DestruirEnemigoYSumarPuntos) {
    auto nivel = nivelVacio();

    nivel[17][30] = 'W';

    Juego juego({nivel});

    juego.aplicarTecla(' ');
    juego.avanzarCuadro();

    EXPECT_EQ(
        juego.cantidadEnemigos(), 0u);

    EXPECT_EQ(
        juego.getMarcador().getPuntos(), 10);

    EXPECT_EQ(
        juego.getEstado(),
        EstadoJuego::Ganado);
}

TEST(JuegoTest, ProyectilEnemigoQuitaVida) {
    auto nivel = nivelVacio();

    // Raso dispara en el cuadro 30:
    // (30 + 30) % 60 == 0.
    nivel[17][30] = 'W';

    Juego juego({nivel});

    // En los cuadros 10, 20 y 30
    // el enemigo avanza hasta x = 33.
    juego.aplicarTecla('d');
    juego.aplicarTecla('d');
    juego.aplicarTecla('d');

    avanzar(juego, 30);

    // El proyectil nace en la fila 18.
    EXPECT_EQ(juego.getNave().getVidas(), 3);

    juego.avanzarCuadro();

    EXPECT_EQ(juego.getNave().getVidas(), 2);
}

TEST(JuegoTest, AvanzarOleada) {
    auto primera = nivelVacio();
    auto segunda = nivelVacio();

    primera[17][30] = 'W';
    segunda[0][10] = 'N';

    Juego juego({primera, segunda});

    juego.aplicarTecla(' ');
    juego.avanzarCuadro();

    EXPECT_EQ(juego.getOleadaActual(), 2u);

    EXPECT_EQ(
        juego.getMarcador().getPuntos(), 10);

    EXPECT_EQ(juego.getNave().getVidas(), 3);

    EXPECT_EQ(
        juego.cantidadProyectiles(), 0u);

    EXPECT_EQ(
        juego.getEstado(),
        EstadoJuego::EnCurso);
}

TEST(JuegoTest, ConservarPosicionEnOleada) {
    auto primera = nivelVacio();
    auto segunda = nivelVacio();

    primera[17][29] = 'W';
    segunda[0][10] = 'N';

    Juego juego({primera, segunda});

    juego.aplicarTecla('a');
    juego.aplicarTecla(' ');
    juego.avanzarCuadro();

    EXPECT_EQ(juego.getOleadaActual(), 2u);

    EXPECT_EQ(
        juego.getNave().getPosicion(),
        Vector2D(29, 19));
}

TEST(JuegoTest, EnemigoLlegaAlFondo) {
    auto nivel = nivelVacio();

    nivel[17][59] = 'W';

    Juego juego({nivel});

    // Cuadro 10: baja a la fila 18.
    // Luego cruza el campo hacia la izquierda.
    // En el cuadro 610 baja a la fila 19.
    avanzar(juego, 610);

    EXPECT_EQ(
        juego.getEstado(),
        EstadoJuego::Perdido);

    EXPECT_EQ(juego.getNave().getVidas(), 0);

    EXPECT_EQ(
        juego.getMarcador().partidasTerminadas(),
        1u);
}

TEST(JuegoTest, CentinelaProvocaDerrota) {
    auto nivel = nivelVacio();

    nivel[17][10] = 'C';

    Juego juego({nivel});

    avanzar(juego, 60);

    EXPECT_EQ(
        juego.getEstado(),
        EstadoJuego::Perdido);

    EXPECT_EQ(juego.getNave().getVidas(), 0);
}

TEST(JuegoTest, ImpactoEnBunker) {
    auto nivel = nivelVacio();

    nivel[0][10] = 'N';
    nivel[17][30] = '#';

    Juego juego({nivel});

    juego.aplicarTecla(' ');
    juego.avanzarCuadro();

    EXPECT_EQ(
        juego.getBunkeres().at(30, 17), 2);

    EXPECT_EQ(
        juego.cantidadProyectiles(), 0u);
}

TEST(JuegoTest, DestruirBunker) {
    auto nivel = nivelVacio();

    nivel[0][10] = 'N';
    nivel[17][30] = '#';

    Juego juego({nivel});

    for (int i = 0; i < 3; i++) {

        juego.aplicarTecla(' ');

        avanzar(juego, 5);
    }

    EXPECT_EQ(
        juego.getBunkeres().at(30, 17), 0);
}

TEST(JuegoTest, EnemigoDestruyeBunker) {
    auto nivel = nivelVacio();

    nivel[2][30] = 'C';
    nivel[3][30] = '#';

    Juego juego({nivel});

    avanzar(juego, 30);

    EXPECT_EQ(
        juego.getBunkeres().at(30, 3), 0);
}

TEST(JuegoTest, ReiniciarPartidaTerminada) {
    auto nivel = nivelVacio();

    nivel[17][30] = 'W';

    Juego juego({nivel});

    juego.aplicarTecla(' ');
    juego.avanzarCuadro();

    ASSERT_EQ(
        juego.getEstado(),
        EstadoJuego::Ganado);

    juego.aplicarTecla('R');

    EXPECT_EQ(
        juego.getEstado(),
        EstadoJuego::EnCurso);

    EXPECT_EQ(juego.getCuadro(), 0);

    EXPECT_EQ(juego.getOleadaActual(), 1u);

    EXPECT_EQ(
        juego.getMarcador().getPuntos(), 0);

    EXPECT_EQ(juego.getNave().getVidas(), 3);

    EXPECT_EQ(
        juego.getMarcador().partidasTerminadas(),
        1u);

    ASSERT_TRUE(
        juego.getMarcador().mejorPuntaje()
            .has_value());

    EXPECT_EQ(
        juego.getMarcador().mejorPuntaje()
            .value(),
        10);
}

TEST(JuegoTest, ReinicioDurantePartidaIgnorado) {
    Juego juego;

    juego.aplicarTecla('a');

    avanzar(juego, 5);

    juego.aplicarTecla('r');

    EXPECT_EQ(juego.getCuadro(), 5);

    EXPECT_EQ(
        juego.getNave().getPosicion(),
        Vector2D(29, 19));
}

TEST(JuegoTest, ComandosTrasVictoria) {
    auto nivel = nivelVacio();

    nivel[17][30] = 'W';

    Juego juego({nivel});

    juego.aplicarTecla(' ');
    juego.avanzarCuadro();

    juego.aplicarTecla('a');
    juego.aplicarTecla('d');
    juego.aplicarTecla(' ');

    avanzar(juego, 10);

    EXPECT_EQ(juego.getCuadro(), 1);

    EXPECT_EQ(
        juego.getNave().getPosicion(),
        Vector2D(30, 19));

    EXPECT_EQ(
        juego.getMarcador().partidasTerminadas(),
        1u);
}

TEST(JuegoTest, ValidarTodasLasOleadas) {
    auto valida = nivelVacio();

    valida[0][10] = 'W';

    std::vector<std::string> invalida{
        "fila incorrecta"
    };

    EXPECT_THROW(
        Juego({valida, invalida}),
        std::invalid_argument);
}

TEST(JuegoTest, DibujarCampo) {
    auto nivel = nivelVacio();

    nivel[0][10] = 'W';
    nivel[14][20] = '#';

    Juego juego({nivel});

    Grilla<char> pantalla(60, 20);

    juego.dibujar(pantalla);

    EXPECT_EQ(pantalla.at(10, 0), 'W');
    EXPECT_EQ(pantalla.at(20, 14), '#');
    EXPECT_EQ(pantalla.at(30, 19), 'A');
    EXPECT_EQ(pantalla.at(0, 0), ' ');
}

TEST(JuegoTest, Salir) {
    Juego juego;

    juego.aplicarTecla('Q');

    EXPECT_TRUE(juego.debeSalir());
}


// ========================================
// PRUEBAS DE COLA DE COMANDOS
// ========================================

TEST(ColaDeComandosTest, EstadoInicial) {
    ColaDeComandos cola;

    EXPECT_TRUE(cola.vacia());
    EXPECT_EQ(cola.cantidad(), 0u);
    EXPECT_FALSE(cola.sacar().has_value());
}

TEST(ColaDeComandosTest, AgregarYSacar) {
    ColaDeComandos cola;

    cola.agregar('a');

    EXPECT_EQ(cola.cantidad(), 1u);

    auto tecla = cola.sacar();

    ASSERT_TRUE(tecla.has_value());

    EXPECT_EQ(tecla.value(), 'a');
    EXPECT_TRUE(cola.vacia());
}

TEST(ColaDeComandosTest, OrdenFIFO) {
    ColaDeComandos cola;

    cola.agregar('a');
    cola.agregar('d');
    cola.agregar(' ');

    for (char esperada : {'a', 'd', ' '}) {

        auto tecla = cola.sacar();

        ASSERT_TRUE(tecla.has_value());

        EXPECT_EQ(tecla.value(), esperada);
    }

    EXPECT_TRUE(cola.vacia());
}

TEST(ColaDeComandosTest, DosProductores) {
    ColaDeComandos cola;

    const int cantidad = 10000;

    std::thread hilo1([&]() {

        for (int i = 0; i < cantidad; i++) {
            cola.agregar('a');
        }
    });

    std::thread hilo2([&]() {

        for (int i = 0; i < cantidad; i++) {
            cola.agregar('d');
        }
    });

    hilo1.join();
    hilo2.join();

    EXPECT_EQ(cola.cantidad(), 20000u);

    int cantidadA = 0;
    int cantidadD = 0;

    while (auto tecla = cola.sacar()) {

        if (tecla.value() == 'a') {
            cantidadA++;
        }

        if (tecla.value() == 'd') {
            cantidadD++;
        }
    }

    EXPECT_EQ(cantidadA, cantidad);
    EXPECT_EQ(cantidadD, cantidad);

    EXPECT_TRUE(cola.vacia());
}