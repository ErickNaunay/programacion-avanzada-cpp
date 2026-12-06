#include <gtest/gtest.h>

#include <sstream>
#include <stdexcept>
#include <utility>
#include <thread>

#include "../src/vector2d.h"
#include "../src/grilla.h"
#include "../src/enemigos.h"
#include "../src/nivel.h"
#include "../src/cola_comandos.h"
#include "../src/juego.h"

TEST(Vector2D, SumaDosVectores) {
    Vector2D a(2, 3);
    Vector2D b(4, 5);

    Vector2D resultado = a + b;

    EXPECT_EQ(resultado, Vector2D(6, 8));
}

TEST(Vector2D, ComparaVectores) {
    Vector2D a(3, 7);
    Vector2D b(3, 7);
    Vector2D c(4, 7);

    EXPECT_TRUE(a == b);
    EXPECT_FALSE(a == c);
}

TEST(Vector2D, SePuedeImprimir) {
    Vector2D vector(5, 9);

    std::ostringstream salida;
    salida << vector;

    EXPECT_EQ(salida.str(), "(5, 9)");
}


TEST(Grilla, LeeYEscribe) {
    Grilla<int> grilla(3, 2);

    grilla.at(1, 1) = 42;

    EXPECT_EQ(grilla.at(1, 1), 42);
}

TEST(Grilla, FueraDeRangoLanza) {
    Grilla<int> grilla(3, 2);

    EXPECT_THROW(grilla.at(-1, 0), std::out_of_range);
    EXPECT_THROW(grilla.at(3, 0), std::out_of_range);
    EXPECT_THROW(grilla.at(0, 2), std::out_of_range);
}

TEST(Grilla, DimensionesInvalidasLanzan) {
    EXPECT_THROW(Grilla<int>(0, 5), std::invalid_argument);
    EXPECT_THROW(Grilla<int>(5, 0), std::invalid_argument);
    EXPECT_THROW(Grilla<int>(-1, 5), std::invalid_argument);
}

TEST(Grilla, OrigenQuedaVacioDespuesDeMover) {
    Grilla<int> original(3, 2);
    original.at(1, 1) = 42;

    Grilla<int> movida(std::move(original));

    EXPECT_EQ(movida.at(1, 1), 42);
    EXPECT_EQ(original.getAncho(), 0);
    EXPECT_EQ(original.getAlto(), 0);
}

TEST(EnemigoRaso, SeMueveCadaDiezCuadros) {
    EnemigoRaso enemigo(Vector2D(10, 5));

    enemigo.mover(9);
    EXPECT_EQ(enemigo.getPosicion(), Vector2D(10, 5));

    enemigo.mover(10);
    EXPECT_EQ(enemigo.getPosicion(), Vector2D(11, 5));
}

TEST(Nivel, CantidadDeFilasInvalidaLanza) {
    std::vector<std::string> descripcion;

    try {
        Nivel nivel(std::move(descripcion));
        FAIL() << "Se esperaba std::invalid_argument";
    } catch (const std::invalid_argument& e) {
        EXPECT_STREQ(e.what(), "cantidad de filas invalida");
    }
}

TEST(Nivel, FilaDeLargoDistintoLanza) {
    std::vector<std::string> descripcion;
    descripcion.push_back(std::string(59, ' '));

    try {
        Nivel nivel(std::move(descripcion));
        FAIL() << "Se esperaba std::invalid_argument";
    } catch (const std::invalid_argument& e) {
        EXPECT_STREQ(e.what(), "fila de largo distinto a 60");
    }
}

TEST(Nivel, CaracterDesconocidoLanza) {
    std::vector<std::string> descripcion;
    std::string fila(60, ' ');
    fila[10] = '?';
    descripcion.push_back(fila);

    try {
        Nivel nivel(std::move(descripcion));
        FAIL() << "Se esperaba std::invalid_argument";
    } catch (const std::invalid_argument& e) {
        EXPECT_STREQ(e.what(), "caracter desconocido en el nivel");
    }
}

TEST(EnemigoZigzag, CambiaDireccionDespuesDeCuatroAvances) {
    EnemigoZigzag enemigo(Vector2D(10, 5));

    enemigo.mover(5);
    EXPECT_EQ(enemigo.getPosicion(), Vector2D(11, 5));

    enemigo.mover(10);
    EXPECT_EQ(enemigo.getPosicion(), Vector2D(12, 5));

    enemigo.mover(15);
    EXPECT_EQ(enemigo.getPosicion(), Vector2D(13, 5));

    enemigo.mover(20);
    EXPECT_EQ(enemigo.getPosicion(), Vector2D(14, 6));

    enemigo.mover(25);
    EXPECT_EQ(enemigo.getPosicion(), Vector2D(13, 6));
}

TEST(Nodriza, RebotaEnElBordeSinBajar) {
    Nodriza enemigo(Vector2D(59, 5));

    enemigo.mover(3);

    EXPECT_EQ(enemigo.getPosicion(), Vector2D(58, 5));
}

#include "../src/arma.h"

TEST(Arma, RespetaCadenciaDeCincoCuadros) {
    Arma arma(5);

    EXPECT_TRUE(arma.puedeDisparar(0));
    arma.registrarDisparo(0);

    EXPECT_FALSE(arma.puedeDisparar(4));
    EXPECT_TRUE(arma.puedeDisparar(5));
}

TEST(ColaDeComandos, DosHilosAgreganSinPerderTeclas) {
    ColaDeComandos cola;

    std::thread hilo1([&cola]() {
        for (int i = 0; i < 1000; i++) {
            cola.agregar('a');
        }
    });

    std::thread hilo2([&cola]() {
        for (int i = 0; i < 1000; i++) {
            cola.agregar('d');
        }
    });

    hilo1.join();
    hilo2.join();

    int cantidad = 0;

    std::optional<char> tecla = cola.sacar();
    while (tecla.has_value()) {
        cantidad++;
        tecla = cola.sacar();
    }

    EXPECT_EQ(cantidad, 2000);
}

std::vector<std::string> nivelVacio() {
    return std::vector<std::string>(18, std::string(60, ' '));
}

TEST(Juego, ProyectilJugadorDestruyeEnemigoYSumaPuntos) {
    std::vector<std::string> descripcion1 = nivelVacio();
    std::vector<std::string> descripcion2 = nivelVacio();
    std::vector<std::string> descripcion3 = nivelVacio();

    descripcion1[5][10] = 'W';
    descripcion2[5][10] = 'W';
    descripcion3[5][10] = 'W';

    std::vector<Nivel> niveles;
    niveles.emplace_back(std::move(descripcion1));
    niveles.emplace_back(std::move(descripcion2));
    niveles.emplace_back(std::move(descripcion3));

    Juego juego(std::move(niveles));

    juego.agregarProyectilParaPrueba(Vector2D(10, 5), TipoProyectil::Jugador);
    juego.avanzarHastaResolverColisionesParaPrueba();

    EXPECT_EQ(juego.getPuntaje(), 10);
}
TEST(Juego, ProyectilEnemigoQuitaUnaVidaALaNave) {
    std::vector<std::string> descripcion1 = nivelVacio();
    std::vector<std::string> descripcion2 = nivelVacio();
    std::vector<std::string> descripcion3 = nivelVacio();

    descripcion1[5][10] = 'W';
    descripcion2[5][10] = 'W';
    descripcion3[5][10] = 'W';

    std::vector<Nivel> niveles;
    niveles.emplace_back(std::move(descripcion1));
    niveles.emplace_back(std::move(descripcion2));
    niveles.emplace_back(std::move(descripcion3));

    Juego juego(std::move(niveles));

    EXPECT_EQ(juego.getVidas(), 3);

    juego.agregarProyectilParaPrueba(
        Vector2D(30, 19),
        TipoProyectil::Enemigo
    );

    juego.avanzarHastaResolverColisionesParaPrueba();

    EXPECT_EQ(juego.getVidas(), 2);
}

TEST(Juego, PasaALaSiguienteOleadaCuandoNoQuedanEnemigos) {
    std::vector<std::string> descripcion1 = nivelVacio();
    std::vector<std::string> descripcion2 = nivelVacio();
    std::vector<std::string> descripcion3 = nivelVacio();

    descripcion1[5][10] = 'W';
    descripcion2[5][20] = 'W';
    descripcion3[5][30] = 'W';

    std::vector<Nivel> niveles;
    niveles.emplace_back(std::move(descripcion1));
    niveles.emplace_back(std::move(descripcion2));
    niveles.emplace_back(std::move(descripcion3));

    Juego juego(std::move(niveles));

    EXPECT_EQ(juego.getOleadaActual(), 1);

    juego.agregarProyectilParaPrueba(Vector2D(10, 5), TipoProyectil::Jugador);
    juego.avanzarHastaResolverColisionesParaPrueba();

    EXPECT_EQ(juego.getOleadaActual(), 2);
}

TEST(Juego, EnemigoQueLlegaAFila19TerminaLaPartida) {
    std::vector<std::string> descripcion1 = nivelVacio();
    std::vector<std::string> descripcion2 = nivelVacio();
    std::vector<std::string> descripcion3 = nivelVacio();

    descripcion1[17][10] = 'M';
    descripcion2[5][10] = 'W';
    descripcion3[5][10] = 'W';

    std::vector<Nivel> niveles;
    niveles.emplace_back(std::move(descripcion1));
    niveles.emplace_back(std::move(descripcion2));
    niveles.emplace_back(std::move(descripcion3));

    Juego juego(std::move(niveles));

    for (int i = 0; i < 40; i++) {
        juego.avanzarCuadro();
    }

    EXPECT_TRUE(juego.termino());
    EXPECT_FALSE(juego.gano());
}