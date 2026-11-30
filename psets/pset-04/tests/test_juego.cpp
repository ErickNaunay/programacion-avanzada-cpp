#include <gtest/gtest.h>

#include <stdexcept>
#include <string>
#include <vector>

#include "juego.h"
#include "oleadas.h"

struct Pieza {
    int x;
    int y;
    char caracter;
};

// Arma una oleada de 18 filas vacias y pone cada pieza en su celda.
static std::vector<std::string> oleadaCon(std::vector<Pieza> piezas) {
    std::vector<std::string> filas(18, std::string(60, ' '));
    for (const Pieza& pieza : piezas) {
        filas[pieza.y][pieza.x] = pieza.caracter;
    }
    return filas;
}

static void avanzar(Juego& juego, int cuadros) {
    for (int i = 0; i < cuadros; i++) {
        juego.avanzarCuadro();
    }
}

TEST(Juego, EmpiezaEnLaOleadaUnoConLaNaveEnSuLugar) {
    Juego juego({oleadaCon({{10, 0, 'W'}})});
    EXPECT_EQ(juego.getOleada(), 1);
    EXPECT_EQ(juego.getCuadro(), 0);
    EXPECT_EQ(juego.getNave().getPosicion(), Vector2D(30, 19));
    EXPECT_EQ(juego.getNave().getVidas(), 3);
    EXPECT_EQ(juego.getMarcador().getPuntos(), 0);
    EXPECT_EQ(juego.getEstado(), EstadoPartida::Jugando);
}

TEST(Juego, ProyectilDestruyeEnemigoYSumaSusPuntos) {
    Juego juego({oleadaCon({{30, 17, 'W'}, {5, 0, 'W'}})});
    juego.aplicarTecla(' ');
    EXPECT_EQ(juego.cantidadDeProyectiles(), 1);
    juego.avanzarCuadro();
    EXPECT_EQ(juego.getMarcador().getPuntos(), 10);
    EXPECT_EQ(juego.cantidadDeEnemigos(), 1);
    EXPECT_EQ(juego.cantidadDeProyectiles(), 0);
}

TEST(Juego, ProyectilEnemigoLeQuitaUnaVidaALaNave) {
    // El raso de la columna 30 avanza en los cuadros 10, 20 y 30 hasta la
    // columna 33, y dispara en el cuadro 30 porque (30 + 30) % 60 == 0.
    Juego juego({oleadaCon({{30, 17, 'W'}})});
    juego.aplicarTecla('d');
    juego.aplicarTecla('d');
    juego.aplicarTecla('d');
    avanzar(juego, 30);
    EXPECT_EQ(juego.cantidadDeProyectiles(), 1);
    EXPECT_EQ(juego.getNave().getVidas(), 3);
    juego.avanzarCuadro();
    EXPECT_EQ(juego.getNave().getVidas(), 2);
    EXPECT_EQ(juego.cantidadDeProyectiles(), 0);
    EXPECT_EQ(juego.getEstado(), EstadoPartida::Jugando);
}

TEST(Juego, PasaALaOleadaSiguienteConservandoLaNave) {
    Juego juego({
        oleadaCon({{31, 17, 'W'}}),
        oleadaCon({{0, 0, 'N'}, {40, 10, '#'}}),
    });
    juego.aplicarTecla('d');
    juego.aplicarTecla(' ');
    juego.avanzarCuadro();
    EXPECT_EQ(juego.getOleada(), 2);
    EXPECT_EQ(juego.getEstado(), EstadoPartida::Jugando);
    EXPECT_EQ(juego.getNave().getPosicion(), Vector2D(31, 19));
    EXPECT_EQ(juego.getMarcador().getPuntos(), 10);
    EXPECT_EQ(juego.cantidadDeEnemigos(), 1);
    EXPECT_EQ(juego.resistenciaDeBunker(40, 10), 3);
}

TEST(Juego, AlDestruirLaUltimaOleadaGanas) {
    Juego juego({oleadaCon({{30, 17, 'W'}})});
    juego.aplicarTecla(' ');
    juego.avanzarCuadro();
    EXPECT_EQ(juego.getEstado(), EstadoPartida::Ganada);
    EXPECT_EQ(juego.getMarcador().partidasTerminadas(), 1);
    EXPECT_EQ(juego.getMarcador().mejorPuntaje().value(), 10);
}

TEST(Juego, EnemigoQueLlegaALaFila19TerminaLaPartida) {
    // El zigzag baja a la fila 18 en el cuadro 20 y a la 19 en el cuadro 40.
    Juego juego({oleadaCon({{0, 17, 'M'}})});
    avanzar(juego, 39);
    EXPECT_EQ(juego.getEstado(), EstadoPartida::Jugando);
    juego.avanzarCuadro();
    EXPECT_EQ(juego.getEstado(), EstadoPartida::Perdida);
    EXPECT_TRUE(juego.getNave().estaDestruida());
    EXPECT_EQ(juego.getMarcador().partidasTerminadas(), 1);
}

TEST(Juego, TerminadaSoloFuncionanRyQ) {
    Juego juego({oleadaCon({{0, 17, 'M'}})});
    avanzar(juego, 40);
    ASSERT_TRUE(juego.partidaTerminada());
    int cuadroFinal = juego.getCuadro();
    juego.aplicarTecla(' ');
    juego.avanzarCuadro();
    EXPECT_EQ(juego.getCuadro(), cuadroFinal);
    EXPECT_EQ(juego.cantidadDeProyectiles(), 0);

    juego.aplicarTecla('r');
    EXPECT_EQ(juego.getEstado(), EstadoPartida::Jugando);
    EXPECT_EQ(juego.getOleada(), 1);
    EXPECT_EQ(juego.getCuadro(), 0);
    EXPECT_EQ(juego.getNave().getVidas(), 3);
    EXPECT_EQ(juego.getNave().getPosicion(), Vector2D(30, 19));
    EXPECT_EQ(juego.getMarcador().getPuntos(), 0);

    EXPECT_FALSE(juego.quiereSalir());
    juego.aplicarTecla('Q');
    EXPECT_TRUE(juego.quiereSalir());
}

TEST(Juego, RJugandoYTeclasDesconocidasSeIgnoran) {
    Juego juego({oleadaCon({{10, 0, 'W'}})});
    juego.aplicarTecla('d');
    juego.aplicarTecla('x');
    juego.aplicarTecla('r');
    juego.avanzarCuadro();
    EXPECT_EQ(juego.getNave().getPosicion(), Vector2D(31, 19));
    EXPECT_EQ(juego.getCuadro(), 1);
    EXPECT_FALSE(juego.traducir('x').has_value());
    EXPECT_EQ(juego.traducir('A').value(), Comando::Izquierda);
}

TEST(Juego, ElDisparoRespetaLaCadencia) {
    Juego juego({oleadaCon({{10, 0, 'W'}})});
    juego.aplicarTecla(' ');
    juego.aplicarTecla(' ');
    EXPECT_EQ(juego.cantidadDeProyectiles(), 1);
    avanzar(juego, 5);
    juego.aplicarTecla(' ');
    EXPECT_EQ(juego.cantidadDeProyectiles(), 2);
}

TEST(Juego, ProyectilGastaElBunkerYDesaparece) {
    Juego juego({oleadaCon({{30, 16, '#'}, {0, 0, 'W'}})});
    juego.aplicarTecla(' ');
    avanzar(juego, 2);
    EXPECT_EQ(juego.resistenciaDeBunker(30, 16), 2);
    EXPECT_EQ(juego.cantidadDeProyectiles(), 0);
    Grilla<char> pantalla(60, 20, ' ');
    juego.dibujar(pantalla);
    EXPECT_EQ(pantalla.at(30, 16), '+');
    EXPECT_EQ(pantalla.at(30, 19), 'A');
}

TEST(Juego, BuscarEnemigoDevuelveOptional) {
    Juego juego({oleadaCon({{10, 3, 'N'}})});
    ASSERT_TRUE(juego.buscarEnemigoEn(Vector2D(10, 3)).has_value());
    EXPECT_EQ(juego.buscarEnemigoEn(Vector2D(10, 3)).value(), 0);
    EXPECT_FALSE(juego.buscarEnemigoEn(Vector2D(11, 3)).has_value());
}

TEST(Juego, ValidaTodasLasOleadasAlConstruir) {
    std::vector<std::string> mala = oleadaCon({{0, 0, 'W'}});
    mala[3] = "corta";
    try {
        Juego juego({oleadaCon({{0, 0, 'W'}}), mala});
        FAIL() << "no lanzo excepcion";
    } catch (const std::invalid_argument& e) {
        EXPECT_EQ(std::string(e.what()), "fila de largo distinto a 60");
    }
    EXPECT_THROW(Juego({}), std::invalid_argument);
}

TEST(Oleadas, TresOleadasValidasConTodosLosTipos) {
    std::vector<std::vector<std::string>> oleadas = oleadasDelJuego();
    ASSERT_GE(oleadas.size(), 3u);
    std::string todo;
    for (const std::vector<std::string>& oleada : oleadas) {
        for (const std::string& fila : oleada) {
            todo += fila;
        }
    }
    for (char c : std::string("WMNB#")) {
        EXPECT_NE(todo.find(c), std::string::npos) << "falta " << c;
    }
    Juego juego(oleadasDelJuego());
    EXPECT_EQ(juego.cantidadDeOleadas(), 3);
}
