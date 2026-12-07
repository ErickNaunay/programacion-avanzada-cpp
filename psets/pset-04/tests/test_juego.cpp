#include <gtest/gtest.h>
#include "../src/juego.h"
#include "../src/oleadas.h"

namespace {

// Arma una oleada de `filas` filas vacias. Despues se le ponen caracteres.
std::vector<std::string> oleadaVacia(int filas) {
    return std::vector<std::string>(filas, std::string(60, ' '));
}

void avanzar(Juego& juego, int cuadros) {
    for (int i = 0; i < cuadros; i++) {
        juego.avanzarCuadro();
    }
}

}  // namespace

TEST(Juego, LasOleadasDelJuegoSonValidas) {
    Juego juego(oleadasDelJuego());
    EXPECT_GE(juego.getCantidadOleadas(), 3);
    EXPECT_EQ(juego.getOleada(), 1);
    EXPECT_EQ(juego.getVidasNave(), 3);
    EXPECT_EQ(juego.getPosicionNave(), Vector2D(30, 19));
}

TEST(Juego, UnaOleadaInvalidaLanzaAlConstruir) {
    auto buena = oleadaVacia(1);
    buena[0][0] = 'W';
    auto mala = oleadaVacia(1);
    mala[0][0] = 'Z';
    EXPECT_THROW(Juego({buena, mala}), std::invalid_argument);
}

TEST(Juego, ProyectilDestruyeEnemigoYSumaPuntos) {
    auto oleada = oleadaVacia(11);
    oleada[10][30] = 'W';
    oleada[0][0] = 'M';  // para que la partida siga despues del impacto
    Juego juego({oleada});

    juego.aplicarTecla(' ');  // nace en (30, 18) y sube una fila por cuadro
    avanzar(juego, 7);
    EXPECT_EQ(juego.enemigoEn(Vector2D(30, 10)), 'W');
    avanzar(juego, 1);        // cuadro 8: llega a la fila 10
    EXPECT_FALSE(juego.enemigoEn(Vector2D(30, 10)).has_value());
    EXPECT_EQ(juego.getPuntos(), 10);
    EXPECT_EQ(juego.cantidadEnemigos(), 1);
    EXPECT_EQ(juego.cantidadProyectiles(), 0);
}

TEST(Juego, ProyectilEnemigoLeQuitaUnaVidaALaNave) {
    auto oleada = oleadaVacia(18);
    oleada[17][30] = 'W';  // en el cuadro 30 esta en la columna 33 y dispara
    Juego juego({oleada});
    juego.aplicarTecla('d');
    juego.aplicarTecla('d');
    juego.aplicarTecla('d');
    EXPECT_EQ(juego.getPosicionNave(), Vector2D(33, 19));

    avanzar(juego, 30);
    EXPECT_EQ(juego.getVidasNave(), 3);
    EXPECT_EQ(juego.cantidadProyectiles(), 1);
    avanzar(juego, 1);
    EXPECT_EQ(juego.getVidasNave(), 2);
    EXPECT_EQ(juego.cantidadProyectiles(), 0);
}

TEST(Juego, PasaALaOleadaSiguiente) {
    auto primera = oleadaVacia(11);
    primera[10][29] = 'W';
    auto segunda = oleadaVacia(2);
    segunda[0][5] = 'M';
    segunda[1][40] = '#';
    Juego juego({primera, segunda});

    juego.aplicarTecla('a');
    juego.aplicarTecla(' ');
    avanzar(juego, 8);

    EXPECT_EQ(juego.getOleada(), 2);
    EXPECT_EQ(juego.cantidadEnemigos(), 1);
    EXPECT_EQ(juego.cantidadProyectiles(), 0);
    EXPECT_EQ(juego.resistenciaBunker(40, 1), 3);
    // La nave conserva posicion, vidas y puntaje.
    EXPECT_EQ(juego.getPosicionNave(), Vector2D(29, 19));
    EXPECT_EQ(juego.getVidasNave(), 3);
    EXPECT_EQ(juego.getPuntos(), 10);
    EXPECT_EQ(juego.getEstado(), EstadoPartida::Jugando);
}

TEST(Juego, EnemigoEnLaFila19TerminaLaPartida) {
    auto oleada = oleadaVacia(18);
    oleada[17][5] = 'M';  // baja a la fila 18 en el cuadro 20 y a la 19 en el 40
    Juego juego({oleada});

    avanzar(juego, 39);
    EXPECT_EQ(juego.getEstado(), EstadoPartida::Jugando);
    avanzar(juego, 1);
    EXPECT_EQ(juego.getEstado(), EstadoPartida::Perdida);
    EXPECT_EQ(juego.getVidasNave(), 0);
    EXPECT_EQ(juego.getMarcador().partidasTerminadas(), 1);

    int cuadro = juego.getCuadro();
    avanzar(juego, 5);
    EXPECT_EQ(juego.getCuadro(), cuadro);  // terminada, ya no avanza
}

TEST(Juego, GanarYEmpezarOtraPartida) {
    auto oleada = oleadaVacia(11);
    oleada[10][30] = 'W';
    Juego juego({oleada});

    juego.aplicarTecla(' ');
    avanzar(juego, 8);
    EXPECT_EQ(juego.getEstado(), EstadoPartida::Ganada);

    juego.aplicarTecla('a');  // con la partida terminada se ignora
    EXPECT_EQ(juego.getPosicionNave(), Vector2D(30, 19));

    juego.aplicarTecla('r');
    EXPECT_EQ(juego.getEstado(), EstadoPartida::Jugando);
    EXPECT_EQ(juego.getPuntos(), 0);
    EXPECT_EQ(juego.getOleada(), 1);
    EXPECT_EQ(juego.cantidadEnemigos(), 1);
    ASSERT_TRUE(juego.getMarcador().mejorPuntaje().has_value());
    EXPECT_EQ(*juego.getMarcador().mejorPuntaje(), 10);
}

TEST(Juego, ProyectilGastaUnBunker) {
    auto oleada = oleadaVacia(17);
    oleada[0][0] = 'W';
    oleada[16][30] = '#';
    Juego juego({oleada});

    juego.aplicarTecla(' ');
    avanzar(juego, 2);  // (30, 18) -> 17 -> 16
    EXPECT_EQ(juego.resistenciaBunker(30, 16), 2);
    EXPECT_EQ(juego.cantidadProyectiles(), 0);
    EXPECT_NE(juego.dibujar().find('+'), std::string::npos);
}

TEST(Juego, LaNaveRespetaLaCadenciaYElBorde) {
    auto oleada = oleadaVacia(1);
    oleada[0][0] = 'W';
    Juego juego({oleada});

    juego.aplicarTecla(' ');
    juego.aplicarTecla(' ');
    EXPECT_EQ(juego.cantidadProyectiles(), 1);
    avanzar(juego, 4);
    juego.aplicarTecla(' ');
    EXPECT_EQ(juego.cantidadProyectiles(), 1);  // cuadro 4 < 0 + 5
    avanzar(juego, 1);
    juego.aplicarTecla(' ');
    EXPECT_EQ(juego.cantidadProyectiles(), 2);

    for (int i = 0; i < 40; i++) juego.aplicarTecla('D');
    EXPECT_EQ(juego.getPosicionNave(), Vector2D(59, 19));
}

TEST(Juego, TeclasDesconocidasSeIgnoranYQSale) {
    auto oleada = oleadaVacia(1);
    oleada[0][0] = 'W';
    Juego juego({oleada});

    EXPECT_FALSE(juego.comandoDe('x').has_value());
    juego.aplicarTecla('x');
    juego.aplicarTecla('r');  // en plena partida no hace nada
    EXPECT_EQ(juego.getPosicionNave(), Vector2D(30, 19));
    EXPECT_FALSE(juego.quiereSalir());
    juego.aplicarTecla('Q');
    EXPECT_TRUE(juego.quiereSalir());
}
