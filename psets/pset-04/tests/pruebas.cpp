#include "../src/Juego.h"

// Pruebas automaticas: comprueban movimientos, disparos, niveles y errores.
#include <gtest/gtest.h>

#include <sstream>
#include <string>
#include <thread>
#include <utility>
#include <vector>

std::vector<std::string> nivelVacio() {
    return std::vector<std::string>(18, std::string(60, ' '));
}

TEST(Vector2DTest, Sumar) {
    Vector2D a(2, 3);
    Vector2D b(4, -1);
    EXPECT_EQ(a + b, Vector2D(6, 2));
}

TEST(Vector2DTest, Comparar) {
    EXPECT_TRUE(Vector2D(2, 3) == Vector2D(2, 3));
    EXPECT_FALSE(Vector2D(2, 3) == Vector2D(3, 2));
}

TEST(Vector2DTest, Imprimir) {
    std::ostringstream salida;
    salida << Vector2D(5, -2);
    EXPECT_EQ(salida.str(), "(5, -2)");
}

TEST(GrillaTest, LeerYEscribir) {
    Grilla<int> numeros(3, 2);
    numeros.at(2, 1) = 9;
    EXPECT_EQ(numeros.at(2, 1), 9);

    Grilla<char> letras(2, 1);
    letras.at(0, 0) = 'A';
    EXPECT_EQ(letras.at(0, 0), 'A');
}

TEST(GrillaTest, FueraDeRango) {
    Grilla<int> g(4, 3);
    EXPECT_THROW(g.at(-1, 0), std::out_of_range);
    EXPECT_THROW(g.at(4, 0), std::out_of_range);
    EXPECT_THROW(g.at(0, 3), std::out_of_range);
}

TEST(GrillaTest, DimensionesInvalidas) {
    EXPECT_THROW((Grilla<int>(0, 3)), std::invalid_argument);
    EXPECT_THROW((Grilla<char>(5, -1)), std::invalid_argument);
}

TEST(GrillaTest, MovimientoDejaOrigenVacio) {
    Grilla<int> primero(3, 2);
    primero.at(1, 1) = 8;
    Grilla<int> segundo(std::move(primero));
    EXPECT_TRUE(primero.estaVacia());
    EXPECT_EQ(primero.getAncho(), 0);
    EXPECT_EQ(segundo.at(1, 1), 8);
}

TEST(GrillaTest, AsignacionDeMovimiento) {
    Grilla<int> primero(2, 2);
    primero.at(1, 1) = 7;
    Grilla<int> segundo(4, 4);
    segundo = std::move(primero);
    EXPECT_TRUE(primero.estaVacia());
    EXPECT_EQ(segundo.at(1, 1), 7);
}

TEST(ArmaTest, Cadencia) {
    Arma arma(5);
    EXPECT_TRUE(arma.disparar(0));
    EXPECT_FALSE(arma.disparar(1));
    EXPECT_FALSE(arma.disparar(4));
    EXPECT_TRUE(arma.disparar(5));
}

TEST(ArmaTest, CadenciaInvalidaNoCambia) {
    Arma arma(5);
    EXPECT_THROW(arma.setCadencia(0), std::invalid_argument);
    EXPECT_EQ(arma.getCadencia(), 5);
    EXPECT_THROW((Arma(-1)), std::invalid_argument);
}

TEST(ArmaTest, PrimeraVezPuedeDispararConCadenciaMayor) {
    Arma arma(20);
    EXPECT_TRUE(arma.disparar(0));
    EXPECT_FALSE(arma.disparar(19));
    EXPECT_TRUE(arma.disparar(20));
}

TEST(EnemigosTest, RasoAvanzaCadaDiezCuadros) {
    EnemigoRaso r(Vector2D(2, 1));
    r.mover(9, 30);
    EXPECT_EQ(r.posicion(), Vector2D(2, 1));
    r.mover(10, 30);
    EXPECT_EQ(r.posicion(), Vector2D(3, 1));
}

TEST(EnemigosTest, RasoBajaEnBorde) {
    EnemigoRaso r(Vector2D(59, 1));
    r.mover(10, 30);
    EXPECT_EQ(r.posicion(), Vector2D(59, 2));
    r.mover(20, 30);
    EXPECT_EQ(r.posicion(), Vector2D(58, 2));
}

TEST(EnemigosTest, RasoDisparaSegunColumnaInicial) {
    EnemigoRaso r(Vector2D(59, 1));
    EXPECT_EQ(r.generarDisparos(1).size(), 1u);
    r.mover(10, 30);
    EXPECT_TRUE(r.generarDisparos(10).empty());
}

TEST(EnemigosTest, ZigzagCambiaDespuesDeCuatroPasos) {
    EnemigoZigzag m(Vector2D(20, 2));
    m.mover(5, 30);
    m.mover(10, 30);
    m.mover(15, 30);
    m.mover(20, 30);
    EXPECT_EQ(m.posicion(), Vector2D(24, 3));
    m.mover(25, 30);
    EXPECT_EQ(m.posicion(), Vector2D(23, 3));
}

TEST(EnemigosTest, ZigzagRebotaSinBajarEnBorde) {
    EnemigoZigzag m(Vector2D(59, 4));
    m.mover(5, 30);
    EXPECT_EQ(m.posicion(), Vector2D(59, 4));
    m.mover(10, 30);
    EXPECT_EQ(m.posicion(), Vector2D(58, 4));
    EXPECT_TRUE(m.generarDisparos(10).empty());
}

TEST(EnemigosTest, NodrizaRebotaYNoBaja) {
    Nodriza n(Vector2D(59, 2));
    n.mover(3, 30);
    EXPECT_EQ(n.posicion(), Vector2D(58, 2));
    n.mover(6, 30);
    EXPECT_EQ(n.posicion(), Vector2D(57, 2));
}

TEST(EnemigosTest, NodrizaCambiaLetraDespuesDeImpacto) {
    Nodriza n(Vector2D(10, 1));
    EXPECT_EQ(n.simbolo(), 'N');
    n.recibirImpacto();
    EXPECT_EQ(n.simbolo(), 'n');
    EXPECT_EQ(n.getVidas(), 2);
    EXPECT_EQ(n.generarDisparos(15).size(), 1u);
}

// /tp solo actua cada 20 cuadros; sus 3 disparos nacen juntos.
TEST(EnemigosTest, TPCadaVeinteCuadrosCercaDeLaNave) {
    EnemigoTP tp(Vector2D(10, 3));
    tp.mover(19, 30);
    EXPECT_EQ(tp.posicion(), Vector2D(10, 3));
    tp.mover(20, 30);
    EXPECT_EQ(tp.posicion(), Vector2D(24, 3));
    EXPECT_EQ(tp.generarDisparos(20).size(), 3u);
    EXPECT_EQ(tp.generarDisparos(21).size(), 0u);
}

TEST(EnemigosTest, TPNuncaSeSaleDelCampo) {
    EnemigoTP tp(Vector2D(10, 3));
    tp.mover(20, 0);
    EXPECT_EQ(tp.posicion(), Vector2D(6, 3));
    tp.mover(40, 59);
    EXPECT_EQ(tp.posicion(), Vector2D(53, 3));
}

TEST(NivelTest, CantidadFilasInvalida) {
    EXPECT_THROW((Nivel({})), std::invalid_argument);
    EXPECT_THROW((Nivel(std::vector<std::string>(19, std::string(60, ' ')))),
                 std::invalid_argument);
    try {
        Nivel n({});
        FAIL();
    } catch (const std::invalid_argument& e) {
        EXPECT_STREQ(e.what(), "cantidad de filas invalida");
    }
}

TEST(NivelTest, LargoDeFilaInvalido) {
    try {
        Nivel n({"demasiado corta"});
        FAIL();
    } catch (const std::invalid_argument& e) {
        EXPECT_STREQ(e.what(), "fila de largo distinto a 60");
    }
}

TEST(NivelTest, CaracterDesconocido) {
    auto filas = nivelVacio();
    filas[0][0] = '@';
    try {
        Nivel n(std::move(filas));
        FAIL();
    } catch (const std::invalid_argument& e) {
        EXPECT_STREQ(e.what(), "caracter desconocido en el nivel");
    }
}

TEST(NivelTest, AceptaTodosLosEnemigos) {
    auto filas = nivelVacio();
    filas[0].replace(0, 5, "WMNX#");
    EXPECT_NO_THROW((Nivel(std::move(filas))));
}

TEST(MarcadorTest, NoPermitePuntosNegativos) {
    Marcador m;
    m.sumar(25);
    EXPECT_THROW(m.sumar(-3), std::invalid_argument);
    EXPECT_EQ(m.getPuntos(), 25);
    EXPECT_FALSE(m.mejorPuntaje().has_value());
}

TEST(MarcadorTest, GuardaMejorPuntaje) {
    Marcador m;
    m.sumar(20);
    m.terminarPartida();
    m.nuevaPartida();
    m.sumar(50);
    m.terminarPartida();
    EXPECT_EQ(m.mejorPuntaje().value(), 50);
    EXPECT_EQ(m.partidasTerminadas(), 2);
}

TEST(JuegoTest, NaveNoSaleDelCampo) {
    Juego juego;
    for (int i = 0; i < 100; ++i) juego.aplicarTecla('a');
    EXPECT_EQ(juego.getPosicionNave(), Vector2D(0, 19));
    for (int i = 0; i < 100; ++i) juego.aplicarTecla('D');
    EXPECT_EQ(juego.getPosicionNave(), Vector2D(59, 19));
}

TEST(JuegoTest, ProyectilDestruyeEnemigoYSumaPuntos) {
    auto filas = nivelVacio();
    filas[17][30] = 'W';
    Juego juego({filas});
    juego.aplicarTecla(' ');
    juego.avanzarCuadro();
    EXPECT_EQ(juego.getPuntos(), 10);
    EXPECT_EQ(juego.getEstado(), EstadoPartida::Ganada);
    EXPECT_EQ(juego.getPartidasTerminadas(), 1);
}

TEST(JuegoTest, ProyectilEnemigoQuitaVidaALaNave) {
    auto filas = nivelVacio();
    filas[17][30] = 'N';
    Juego juego({filas});
    for (int i = 0; i < 5; ++i) juego.aplicarTecla('d');
    for (int i = 0; i < 16; ++i) juego.avanzarCuadro();
    EXPECT_EQ(juego.getVidas(), 2);
    EXPECT_EQ(juego.getEstado(), EstadoPartida::Jugando);
}

TEST(JuegoTest, PasaALaSiguienteOleada) {
    auto primera = nivelVacio();
    auto segunda = nivelVacio();
    primera[17][30] = 'W';
    segunda[1][7] = 'M';
    Juego juego({primera, segunda});
    juego.aplicarTecla(' ');
    juego.avanzarCuadro();
    EXPECT_EQ(juego.getOleada(), 2);
    EXPECT_EQ(juego.getPuntos(), 10);
    EXPECT_EQ(juego.getCantidadProyectiles(), 0);
}

TEST(JuegoTest, EnemigoEnFilaDiecinueveHacePerder) {
    auto filas = nivelVacio();
    // Los niveles llegan a la fila 17. El Raso bajara en dos rebotes.
    filas[17][59] = 'W';
    Juego juego({filas});
    for (int i = 0; i < 1200 && juego.getEstado() == EstadoPartida::Jugando; ++i) {
        juego.avanzarCuadro();
    }
    EXPECT_EQ(juego.getEstado(), EstadoPartida::Perdida);
    EXPECT_EQ(juego.getVidas(), 0);
}

TEST(JuegoTest, ReiniciarSoloConPartidaTerminada) {
    auto filas = nivelVacio();
    filas[17][30] = 'W';
    Juego juego({filas});
    juego.aplicarTecla('r');
    juego.aplicarTecla(' ');
    juego.avanzarCuadro();
    EXPECT_EQ(juego.getEstado(), EstadoPartida::Ganada);
    juego.aplicarTecla('a');
    EXPECT_EQ(juego.getPosicionNave(), Vector2D(30, 19));
    juego.aplicarTecla('R');
    EXPECT_EQ(juego.getCuadro(), 0);
    EXPECT_EQ(juego.getPuntos(), 0);
    EXPECT_EQ(juego.getEstado(), EstadoPartida::Jugando);
    EXPECT_EQ(juego.getPartidasTerminadas(), 1);
}

TEST(JuegoTest, BunquerResisteTresDisparos) {
    auto filas = nivelVacio();
    filas[17][30] = '#';
    filas[0][0] = 'N';
    Juego juego({filas});
    EXPECT_EQ(juego.getBunkeres().at(30, 17), 3);
    for (int i = 0; i < 3; ++i) {
        juego.aplicarTecla(' ');
        juego.avanzarCuadro();
        for (int c = 0; c < 4; ++c) juego.avanzarCuadro();
    }
    EXPECT_EQ(juego.getBunkeres().at(30, 17), 0);
}

TEST(JuegoTest, NuevoJuegoValidaTodasLasOleadas) {
    auto buena = nivelVacio();
    buena[0][0] = 'W';
    auto mala = nivelVacio();
    mala[2][10] = '%';
    EXPECT_THROW((Juego({buena, mala})), std::invalid_argument);
}

TEST(ColaDeComandosTest, DosHilosSinPerderTeclas) {
    ColaDeComandos cola;
    std::thread uno([&cola]() {
        for (int i = 0; i < 1000; ++i) cola.agregar('a');
    });
    std::thread dos([&cola]() {
        for (int i = 0; i < 1000; ++i) cola.agregar('d');
    });
    uno.join();
    dos.join();
    int cuentaA = 0;
    int cuentaD = 0;
    while (auto tecla = cola.sacar()) {
        if (*tecla == 'a') ++cuentaA;
        if (*tecla == 'd') ++cuentaD;
    }
    EXPECT_EQ(cuentaA, 1000);
    EXPECT_EQ(cuentaD, 1000);
    EXPECT_FALSE(cola.sacar().has_value());
}
