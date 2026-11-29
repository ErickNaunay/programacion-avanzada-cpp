#include <gtest/gtest.h>

#include <sstream>
#include <stdexcept>
#include <string>
#include <thread>
#include <utility>
#include <vector>

#include "../src/cola_comandos.h"
#include "../src/enemigos.h"
#include "../src/grilla.h"
#include "../src/juego.h"
#include "../src/jugador.h"
#include "../src/nivel.h"
#include "../src/vector2d.h"

TEST(Vector2D, Operadores) {
    Vector2D a(2, 3);
    Vector2D b(4, 5);

    EXPECT_EQ(a + b, Vector2D(6, 8));
    EXPECT_TRUE(Vector2D(3, 7) == Vector2D(3, 7));

    std::ostringstream salida;
    salida << Vector2D(1, 9);

    EXPECT_EQ(salida.str(), "(1, 9)");
}

TEST(Grilla, LeerYEscribir) {
    Grilla<int> grilla(3, 2);

    grilla.at(1, 1) = 8;

    EXPECT_EQ(grilla.at(1, 1), 8);
}

TEST(Grilla, Errores) {
    EXPECT_THROW(Grilla<int>(0, 2), std::invalid_argument);

    Grilla<int> grilla(2, 2);

    EXPECT_THROW(grilla.at(2, 0), std::out_of_range);
    EXPECT_THROW(grilla.at(-1, 0), std::out_of_range);
}

TEST(Grilla, MovimientoDejaOrigenVacio) {
    Grilla<int> origen(2, 2);
    origen.at(0, 0) = 5;

    Grilla<int> destino(std::move(origen));

    EXPECT_EQ(destino.at(0, 0), 5);
    EXPECT_EQ(origen.getAncho(), 0);
    EXPECT_EQ(origen.getAlto(), 0);
}

TEST(Arma, CadenciaEInvariante) {
    Arma arma(5);

    EXPECT_TRUE(arma.disparar(0));
    EXPECT_FALSE(arma.disparar(4));
    EXPECT_TRUE(arma.disparar(5));

    EXPECT_THROW(arma.cambiarCadencia(0), std::invalid_argument);
    EXPECT_EQ(arma.getCadencia(), 5);
}

TEST(EnemigoRaso, MovimientoYBorde) {
    EnemigoRaso normal(Vector2D(10, 2));
    normal.mover(10);

    EXPECT_EQ(normal.getPosicion(), Vector2D(11, 2));

    EnemigoRaso borde(Vector2D(59, 2));
    borde.mover(10);

    EXPECT_EQ(borde.getPosicion(), Vector2D(59, 3));
}

TEST(EnemigoZigzag, MovimientoYBorde) {
    EnemigoZigzag normal(Vector2D(10, 2));
    normal.mover(5);

    EXPECT_EQ(normal.getPosicion(), Vector2D(11, 2));

    EnemigoZigzag borde(Vector2D(59, 2));
    borde.mover(5);

    EXPECT_EQ(borde.getPosicion(), Vector2D(59, 2));

    borde.mover(10);

    EXPECT_EQ(borde.getPosicion(), Vector2D(58, 2));
}

TEST(Nodriza, MovimientoBordeYSimbolo) {
    Nodriza nodriza(Vector2D(59, 2));

    nodriza.mover(3);

    EXPECT_EQ(nodriza.getPosicion(), Vector2D(58, 2));
    EXPECT_EQ(nodriza.simbolo(), 'N');

    nodriza.recibirImpacto();

    EXPECT_EQ(nodriza.simbolo(), 'n');
}

TEST(EnemigoFantasma, ComportamientoPropio) {
    EnemigoFantasma fantasma(Vector2D(10, 2));

    fantasma.mover(3);
    EXPECT_EQ(fantasma.getPosicion(), Vector2D(10, 2));

    fantasma.mover(4);
    EXPECT_EQ(fantasma.getPosicion(), Vector2D(11, 2));

    EXPECT_TRUE(fantasma.debeDisparar(30));
    EXPECT_EQ(fantasma.puntos(), 50);

    EnemigoFantasma borde(Vector2D(59, 2));
    borde.mover(4);

    EXPECT_EQ(borde.getPosicion(), Vector2D(59, 3));
}


TEST(Nivel, TresExcepciones) {
    try {
        Nivel nivel({});
        FAIL();
    } catch (const std::invalid_argument& error) {
        EXPECT_STREQ(error.what(), "cantidad de filas invalida");
    }

    try {
        Nivel nivel({std::string(59, ' ')});
        FAIL();
    } catch (const std::invalid_argument& error) {
        EXPECT_STREQ(error.what(), "fila de largo distinto a 60");
    }

    std::string fila(60, ' ');
    fila[5] = '?';

    try {
        Nivel nivel({fila});
        FAIL();
    } catch (const std::invalid_argument& error) {
        EXPECT_STREQ(error.what(), "caracter desconocido en el nivel");
    }
}

TEST(Juego, ProyectilDestruyeEnemigoYSumaPuntos) {
    std::vector<std::string> filas(18, std::string(60, ' '));
    filas[17][30] = 'W';

    Juego juego({filas});

    juego.aplicarTecla(' ');
    juego.avanzarCuadro();

    EXPECT_EQ(juego.getPuntos(), 10);
    EXPECT_EQ(juego.cantidadEnemigos(), 0);
}

TEST(Juego, ProyectilEnemigoQuitaUnaVida) {
    std::vector<std::string> filas(18, std::string(60, ' '));
    filas[17][59] = 'W';

    Juego juego({filas});

    for (int i = 0; i < 29; i++) {
        juego.aplicarTecla('d');
    }

    juego.avanzarCuadro();
    juego.avanzarCuadro();

    EXPECT_EQ(juego.getVidas(), 2);
}

TEST(Juego, PasaALaSiguienteOleada) {
    std::vector<std::string> primera(18, std::string(60, ' '));
    primera[17][30] = 'W';

    std::vector<std::string> segunda(2, std::string(60, ' '));
    segunda[1][10] = 'M';

    Juego juego({primera, segunda});

    juego.aplicarTecla(' ');
    juego.avanzarCuadro();

    EXPECT_EQ(juego.getOleada(), 2);
    EXPECT_EQ(juego.cantidadEnemigos(), 1);
}

TEST(Juego, EnemigoEnFila19TerminaPartida) {
    std::vector<std::string> filas(18, std::string(60, ' '));
    filas[17][59] = 'W';

    Juego juego({filas});

    for (int cuadro = 0; cuadro < 610; cuadro++) {
        juego.avanzarCuadro();
    }

    EXPECT_TRUE(juego.estaTerminada());
    EXPECT_EQ(juego.getVidas(), 0);
}

TEST(ColaDeComandos, DosHilosNoPierdenTeclas) {
    ColaDeComandos cola;

    auto agregar = [&cola]() {
        for (int i = 0; i < 1000; i++) {
            cola.agregar('a');
        }
    };

    std::thread primero(agregar);
    std::thread segundo(agregar);

    primero.join();
    segundo.join();

    int total = 0;

    while (cola.sacar().has_value()) {
        total++;
    }

    EXPECT_EQ(total, 2000);
}