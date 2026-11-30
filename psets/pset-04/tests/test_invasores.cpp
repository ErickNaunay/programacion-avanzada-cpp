#include <gtest/gtest.h>

#include <sstream>
#include <stdexcept>
#include <string>
#include <thread>
#include <utility>
#include <vector>

#include "arma.h"
#include "cola_comandos.h"
#include "enemigos.h"
#include "grilla.h"
#include "juego.h"
#include "nivel.h"
#include "vector2d.h"

TEST(Vector2DTest, OperadoresSumaIgualdadSalida) {
    Vector2D a(3, 4);
    Vector2D b(2, -1);
    Vector2D suma = a + b;
    EXPECT_EQ(suma, Vector2D(5, 3));

    std::ostringstream oss;
    oss << suma;
    EXPECT_EQ(oss.str(), "(5, 3)");
}

TEST(GrillaTest, LeerEscribirYFueraDeRango) {
    Grilla<int> g(10, 5, 0);
    g.at(3, 2) = 7;
    EXPECT_EQ(g.at(3, 2), 7);
    EXPECT_THROW(g.at(-1, 0), std::out_of_range);
    EXPECT_THROW(g.at(10, 0), std::out_of_range);
    EXPECT_THROW(g.at(0, 5), std::out_of_range);
}

TEST(GrillaTest, DimensionesInvalidasYMovimiento) {
    EXPECT_THROW(Grilla<char>(0, 5), std::invalid_argument);
    EXPECT_THROW(Grilla<char>(5, -2), std::invalid_argument);

    Grilla<char> origen(4, 3, 'X');
    Grilla<char> destino(std::move(origen));
    EXPECT_EQ(origen.ancho(), 0);
    EXPECT_EQ(origen.alto(), 0);
    EXPECT_EQ(destino.ancho(), 4);
    EXPECT_EQ(destino.at(1, 1), 'X');
}

TEST(ArmaTest, CadenciaEInvariante) {
    EXPECT_THROW(Arma(0), std::invalid_argument);
    EXPECT_THROW(Arma(-3), std::invalid_argument);

    Arma arma(5);
    EXPECT_THROW(arma.setCadencia(0), std::invalid_argument);
    EXPECT_EQ(arma.cadencia(), 5);

    EXPECT_TRUE(arma.intentarDisparar(10));
    EXPECT_FALSE(arma.intentarDisparar(14));
    EXPECT_TRUE(arma.intentarDisparar(15));
}

TEST(EnemigosTest, RasoAvanzaYBajaEnBorde) {
    EnemigoRaso raso(Vector2D(59, 2));
    raso.actualizar(10);
    EXPECT_EQ(raso.posicion(), Vector2D(59, 3));
    raso.actualizar(20);
    EXPECT_EQ(raso.posicion(), Vector2D(58, 3));
}

TEST(EnemigosTest, ZigzagCambiaDireccionTrasCuatroPasos) {
    EnemigoZigzag zigzag(Vector2D(10, 1));
    zigzag.actualizar(5);
    zigzag.actualizar(10);
    zigzag.actualizar(15);
    zigzag.actualizar(20);
    EXPECT_EQ(zigzag.posicion(), Vector2D(14, 1));
    zigzag.actualizar(25);
    EXPECT_EQ(zigzag.posicion(), Vector2D(14, 2));
    zigzag.actualizar(30);
    EXPECT_EQ(zigzag.posicion(), Vector2D(13, 2));
}

TEST(EnemigosTest, NodrizaRebotaYCambiaSimboloAlRecibirImpacto) {
    Nodriza nodriza(Vector2D(59, 0));
    Grilla<char> pantalla(60, 20, ' ');
    nodriza.dibujar(pantalla);
    EXPECT_EQ(pantalla.at(59, 0), 'N');

    nodriza.recibirImpacto();
    nodriza.actualizar(3);
    EXPECT_EQ(nodriza.posicion(), Vector2D(58, 0));

    nodriza.dibujar(pantalla);
    EXPECT_EQ(pantalla.at(58, 0), 'n');
}

TEST(EnemigosTest, InterceptorExtensionAvanzaYDispara) {
    EnemigoInterceptor interceptor(Vector2D(59, 1));
    interceptor.actualizar(4);
    EXPECT_EQ(interceptor.posicion(), Vector2D(59, 2));
    EXPECT_TRUE(interceptor.debeDisparar(25));
    EXPECT_FALSE(interceptor.debeDisparar(24));
    EXPECT_EQ(interceptor.puntos(), 50);
}

TEST(NivelTest, ExcepcionCantidadFilasInvalida) {
    std::vector<std::string> vacio;
    EXPECT_THROW(Nivel{vacio}, std::invalid_argument);

    std::vector<std::string> demasiadas(19, std::string(60, ' '));
    EXPECT_THROW(Nivel{demasiadas}, std::invalid_argument);
}

TEST(NivelTest, ExcepcionFilaLargoDistintoA60) {
    std::vector<std::string> corta = {std::string(59, ' ')};
    EXPECT_THROW(Nivel{corta}, std::invalid_argument);
}

TEST(NivelTest, ExcepcionCaracterDesconocido) {
    std::string fila(60, ' ');
    fila[10] = 'Z';
    std::vector<std::string> nivelInvalido = {fila};
    EXPECT_THROW(Nivel{nivelInvalido}, std::invalid_argument);
}

TEST(NivelTest, NivelValidoYMovimiento) {
    std::string fila(60, ' ');
    fila[0] = 'W';
    fila[1] = '#';
    Nivel n1({fila});
    Nivel n2(std::move(n1));
    EXPECT_EQ(n2.filas().size(), 1u);
    EXPECT_EQ(n2.filas()[0][0], 'W');
}

TEST(JuegoTest, ProyectilDestruyeEnemigoYSumaPuntos) {
    std::vector<std::string> filas(18, std::string(60, ' '));
    filas[16][30] = 'W'; // Justo encima de la nave en (30, 19)
    std::vector<Nivel> oleadas;
    oleadas.emplace_back(std::move(filas));
    oleadas.emplace_back(std::vector<std::string>{std::string(60, ' ')});
    oleadas.back().filas(); // Evita ganar inmediatamente tras destruir el primero
    // Ponemos un enemigo lejos en la segunda oleada
    std::vector<std::string> filas2(1, std::string(60, ' '));
    filas2[0][0] = 'W';
    std::vector<Nivel> dosOleadas;
    std::vector<std::string> f1(18, std::string(60, ' '));
    f1[16][30] = 'W';
    dosOleadas.emplace_back(std::move(f1));
    dosOleadas.emplace_back(std::move(filas2));

    Juego juego(std::move(dosOleadas));
    juego.aplicarTecla(' '); // Dispara desde (30, 18) en cuadro 0
    juego.avanzarCuadro();   // Cuadro 1: proyectil sube a (30, 17), impacta al W que estaba en 16?
    // En cuadro 1: proyectil en 18 -> 17. En cuadro 2: proyectil en 17 -> 16, colisiona con W en (30, 16)
    juego.avanzarCuadro();
    EXPECT_EQ(juego.marcador().puntaje(), 10);
}

TEST(JuegoTest, ProyectilEnemigoQuitaVidaANave) {
    std::vector<std::string> f1(18, std::string(60, ' '));
    // Nodriza en (30, 17): en cuadro 15 dispara en (30, 18), en cuadro 16 baja a (30, 19) y pega a la nave
    f1[17][30] = 'N';
    std::vector<Nivel> oleadas;
    oleadas.emplace_back(std::move(f1));

    Juego juego(std::move(oleadas));
    // Movemos la nave fuera en los cuadros 1..14 y la regresamos a 30 en el 15
    for (int c = 0; c < 14; c++) {
        juego.avanzarCuadro();
    }
    // Cuadro 15: Nodriza esta en x = 30 + 5 = 35 (avanzo en 3, 6, 9, 12, 15)
    // Colocamos la nave en x = 35
    for (int i = 0; i < 5; i++) {
        juego.aplicarTecla('d');
    }
    juego.avanzarCuadro(); // Cuadro 15: Nodriza en (35, 17) dispara proyectil en (35, 18)
    juego.avanzarCuadro(); // Cuadro 16: proyectil baja a (35, 19) e impacta a la nave en (35, 19)
    EXPECT_EQ(juego.nave().vidas(), 2);
}

TEST(JuegoTest, PasoAOleadaSiguiente) {
    std::vector<std::string> f1(18, std::string(60, ' '));
    f1[17][30] = 'W';
    std::vector<std::string> f2(1, std::string(60, ' '));
    f2[0][5] = 'M';

    std::vector<Nivel> oleadas;
    oleadas.emplace_back(std::move(f1));
    oleadas.emplace_back(std::move(f2));

    Juego juego(std::move(oleadas));
    EXPECT_EQ(juego.oleadaActual(), 1);
    juego.aplicarTecla(' '); // Disparo nace en (30, 18)
    juego.avanzarCuadro();   // Cuadro 1: sube a (30, 17) y destruye al W -> pasa a oleada 2
    EXPECT_EQ(juego.oleadaActual(), 2);
    EXPECT_EQ(juego.marcador().puntaje(), 10);
}

TEST(JuegoTest, FinDePartidaCuandoEnemigoLlegaAFila19) {
    std::vector<std::string> f1(18, std::string(60, ' '));
    f1[17][59] = 'W'; // Cuadro 10: baja a fila 18; cuadros 20..600: llega a x=0; cuadro 610: toca borde izquierdo y baja a fila 19
    std::vector<Nivel> oleadas;
    oleadas.emplace_back(std::move(f1));

    Juego juego(std::move(oleadas));
    for (int c = 0; c < 610; c++) {
        juego.avanzarCuadro();
    }
    EXPECT_EQ(juego.estado(), EstadoPartida::Perdida);
    EXPECT_EQ(juego.nave().vidas(), 0);
}

TEST(ColaDeComandosTest, DosHilosAgreganSinPerderTeclas) {
    ColaDeComandos cola;
    auto productor = [&]() {
        for (int i = 0; i < 1000; i++) {
            cola.agregar('a');
        }
    };

    std::thread t1(productor);
    std::thread t2(productor);
    t1.join();
    t2.join();

    int total = 0;
    while (cola.sacar().has_value()) {
        total++;
    }
    EXPECT_EQ(total, 2000);
}