#include <gtest/gtest.h>
#include <sstream>
#include <utility>
#include <stdexcept>
#include <type_traits>
#include <vector>
#include <string>

#include "../src/vector2d.h"
#include "../src/grilla.h"
#include "../src/dibujable.h"
#include "../src/colisionable.h"
#include "../src/entidad.h"
#include "../src/enemigo.h"
#include "../src/nivel.h"


// ========================================
// CLASE AUXILIAR
// ========================================

class EntidadDePrueba : public Entidad {
public:
    EntidadDePrueba(Vector2D posicion, int vidas)
        : Entidad(posicion, vidas) {}

    char getSimbolo() const override {
        return 'X';
    }
};


// ========================================
// PRUEBAS DE VECTOR2D
// ========================================

// Prueba 1
TEST(Vector2DTest, Suma) {
    Vector2D a(3, 2);
    Vector2D b(2, 2);

    EXPECT_EQ(a + b, Vector2D(5, 4));
}

// Prueba 2
TEST(Vector2DTest, Igualdad) {
    EXPECT_TRUE(Vector2D(3, 4) == Vector2D(3, 4));
    EXPECT_FALSE(Vector2D(3, 4) == Vector2D(4, 3));
}

// Prueba 3
TEST(Vector2DTest, Impresion) {
    std::ostringstream salida;

    salida << Vector2D(30, 19);

    EXPECT_EQ(salida.str(), "(30, 19)");
}


// ========================================
// PRUEBAS DE GRILLA
// ========================================

// Prueba 4
TEST(GrillaTest, LecturaYEscritura) {
    Grilla<int> grilla(60, 20);

    grilla.at(10, 5) = 3;

    EXPECT_EQ(grilla.at(10, 5), 3);
    EXPECT_EQ(grilla.at(0, 0), 0);
}

// Prueba 5
TEST(GrillaTest, FueraDeRango) {
    Grilla<int> grilla(60, 20);

    EXPECT_THROW(grilla.at(-1, 0), std::out_of_range);
    EXPECT_THROW(grilla.at(60, 0), std::out_of_range);
    EXPECT_THROW(grilla.at(0, -1), std::out_of_range);
    EXPECT_THROW(grilla.at(0, 20), std::out_of_range);
}

// Prueba 6
TEST(GrillaTest, DimensionesInvalidas) {
    EXPECT_THROW(Grilla<int>(0, 20),
                 std::invalid_argument);

    EXPECT_THROW(Grilla<int>(60, -1),
                 std::invalid_argument);
}

// Prueba 7
TEST(GrillaTest, ConstructorMovimiento) {
    Grilla<int> original(60, 20);
    original.at(10, 5) = 3;

    Grilla<int> nueva(std::move(original));

    EXPECT_EQ(nueva.at(10, 5), 3);
    EXPECT_EQ(nueva.getAncho(), 60);
    EXPECT_EQ(nueva.getAlto(), 20);

    EXPECT_EQ(original.getAncho(), 0);
    EXPECT_EQ(original.getAlto(), 0);

    EXPECT_THROW(original.at(0, 0),
                 std::out_of_range);
}

// Prueba 8
TEST(GrillaTest, AsignacionMovimiento) {
    Grilla<int> original(60, 20);
    Grilla<int> destino(5, 5);

    original.at(10, 5) = 2;

    destino = std::move(original);

    EXPECT_EQ(destino.at(10, 5), 2);
    EXPECT_EQ(destino.getAncho(), 60);
    EXPECT_EQ(destino.getAlto(), 20);

    EXPECT_EQ(original.getAncho(), 0);
    EXPECT_EQ(original.getAlto(), 0);
}


// ========================================
// PRUEBAS DE INTERFACES
// ========================================

// Prueba 9
TEST(InterfacesTest, DibujableEsAbstracta) {
    EXPECT_TRUE(
        std::is_abstract_v<Dibujable>);

    EXPECT_TRUE(
        std::has_virtual_destructor_v<Dibujable>);
}

// Prueba 10
TEST(InterfacesTest, ColisionableEsAbstracta) {
    EXPECT_TRUE(
        std::is_abstract_v<Colisionable>);

    EXPECT_TRUE(
        std::has_virtual_destructor_v<Colisionable>);
}


// ========================================
// PRUEBAS DE ENTIDAD
// ========================================

// Prueba 11
TEST(EntidadTest, EsAbstracta) {
    EXPECT_TRUE(std::is_abstract_v<Entidad>);

    EXPECT_TRUE(
        std::has_virtual_destructor_v<Entidad>);
}

// Prueba 12
TEST(EntidadTest, EstadoInicial) {
    EntidadDePrueba entidad(Vector2D(10, 5), 3);

    EXPECT_EQ(entidad.getPosicion(),
              Vector2D(10, 5));

    EXPECT_EQ(entidad.getVidas(), 3);

    EXPECT_FALSE(entidad.estaDestruida());
}

// Prueba 13
TEST(EntidadTest, RecibirImpactos) {
    EntidadDePrueba entidad(Vector2D(10, 5), 3);

    entidad.recibirImpacto();

    EXPECT_EQ(entidad.getVidas(), 2);
    EXPECT_FALSE(entidad.estaDestruida());

    entidad.recibirImpacto();
    entidad.recibirImpacto();

    EXPECT_EQ(entidad.getVidas(), 0);
    EXPECT_TRUE(entidad.estaDestruida());

    entidad.recibirImpacto();

    EXPECT_EQ(entidad.getVidas(), 0);
}

// Prueba 14
TEST(EntidadTest, Dibujar) {
    Grilla<char> pantalla(60, 20);

    EntidadDePrueba entidad(Vector2D(10, 5), 1);

    entidad.dibujar(pantalla);

    EXPECT_EQ(pantalla.at(10, 5), 'X');
}

// Prueba 15
TEST(EntidadTest, VidasInvalidas) {
    EXPECT_THROW(
        EntidadDePrueba(Vector2D(0, 0), 0),
        std::invalid_argument);

    EXPECT_THROW(
        EntidadDePrueba(Vector2D(0, 0), -1),
        std::invalid_argument);
}

// Prueba 16
TEST(EntidadTest, DibujarFueraDelCampo) {
    Grilla<char> pantalla(60, 20);

    EntidadDePrueba entidad(Vector2D(60, 5), 1);

    EXPECT_NO_THROW(entidad.dibujar(pantalla));
}


// ========================================
// PRUEBAS DE ENEMIGO
// ========================================

// Prueba 17
TEST(EnemigoTest, EsAbstracta) {
    EXPECT_TRUE(std::is_abstract_v<Enemigo>);

    EXPECT_TRUE(
        std::has_virtual_destructor_v<Enemigo>);
}


// ========================================
// PRUEBAS DE ENEMIGO RASO
// ========================================

// Prueba 18
TEST(EnemigoRasoTest, EstadoInicial) {
    EnemigoRaso enemigo(Vector2D(10, 2));

    EXPECT_EQ(enemigo.getVidas(), 1);
    EXPECT_EQ(enemigo.getPuntos(), 10);
    EXPECT_EQ(enemigo.getSimbolo(), 'W');
    EXPECT_EQ(enemigo.getPosicion(), Vector2D(10, 2));
}

// Prueba 19
TEST(EnemigoRasoTest, Movimiento) {
    EnemigoRaso enemigo(Vector2D(10, 2));

    enemigo.mover(9, 60);

    EXPECT_EQ(enemigo.getPosicion(),
              Vector2D(10, 2));

    enemigo.mover(10, 60);

    EXPECT_EQ(enemigo.getPosicion(),
              Vector2D(11, 2));
}

// Prueba 20
TEST(EnemigoRasoTest, MovimientoEnBorde) {
    EnemigoRaso enemigo(Vector2D(59, 2));

    enemigo.mover(10, 60);

    EXPECT_EQ(enemigo.getPosicion(),
              Vector2D(59, 3));

    enemigo.mover(20, 60);

    EXPECT_EQ(enemigo.getPosicion(),
              Vector2D(58, 3));
}

// Prueba 21
TEST(EnemigoRasoTest, Disparo) {
    EnemigoRaso enemigo(Vector2D(20, 2));

    enemigo.mover(10, 60);

    EXPECT_FALSE(enemigo.debeDisparar(39));
    EXPECT_TRUE(enemigo.debeDisparar(40));
    EXPECT_FALSE(enemigo.debeDisparar(41));
    EXPECT_TRUE(enemigo.debeDisparar(100));
}


// ========================================
// PRUEBAS DE ENEMIGO ZIGZAG
// ========================================

// Prueba 22
TEST(EnemigoZigzagTest, EstadoInicial) {
    EnemigoZigzag enemigo(Vector2D(10, 2));

    EXPECT_EQ(enemigo.getVidas(), 1);
    EXPECT_EQ(enemigo.getPuntos(), 20);
    EXPECT_EQ(enemigo.getSimbolo(), 'M');

    EXPECT_FALSE(enemigo.debeDisparar(60));
}

// Prueba 23
TEST(EnemigoZigzagTest, Movimiento) {
    EnemigoZigzag enemigo(Vector2D(10, 2));

    enemigo.mover(4, 60);

    EXPECT_EQ(enemigo.getPosicion(),
              Vector2D(10, 2));

    enemigo.mover(5, 60);
    enemigo.mover(10, 60);
    enemigo.mover(15, 60);
    enemigo.mover(20, 60);

    EXPECT_EQ(enemigo.getPosicion(),
              Vector2D(14, 3));

    enemigo.mover(25, 60);

    EXPECT_EQ(enemigo.getPosicion(),
              Vector2D(13, 3));
}

// Prueba 24
TEST(EnemigoZigzagTest, MovimientoEnBorde) {
    EnemigoZigzag enemigo(Vector2D(59, 2));

    enemigo.mover(5, 60);

    EXPECT_EQ(enemigo.getPosicion(),
              Vector2D(59, 2));

    enemigo.mover(10, 60);

    EXPECT_EQ(enemigo.getPosicion(),
              Vector2D(58, 2));
}


// ========================================
// PRUEBAS DE NODRIZA
// ========================================

// Prueba 25
TEST(NodrizaTest, EstadoInicial) {
    Nodriza enemigo(Vector2D(10, 2));

    EXPECT_EQ(enemigo.getVidas(), 3);
    EXPECT_EQ(enemigo.getPuntos(), 100);
    EXPECT_EQ(enemigo.getSimbolo(), 'N');
}

// Prueba 26
TEST(NodrizaTest, Movimiento) {
    Nodriza enemigo(Vector2D(10, 2));

    enemigo.mover(2, 60);

    EXPECT_EQ(enemigo.getPosicion(),
              Vector2D(10, 2));

    enemigo.mover(3, 60);

    EXPECT_EQ(enemigo.getPosicion(),
              Vector2D(11, 2));
}

// Prueba 27
TEST(NodrizaTest, MovimientoEnBorde) {
    Nodriza enemigo(Vector2D(59, 2));

    enemigo.mover(3, 60);

    EXPECT_EQ(enemigo.getPosicion(),
              Vector2D(58, 2));

    enemigo.mover(6, 60);

    EXPECT_EQ(enemigo.getPosicion(),
              Vector2D(57, 2));
}

// Prueba 28
TEST(NodrizaTest, Disparo) {
    Nodriza enemigo(Vector2D(10, 2));

    EXPECT_FALSE(enemigo.debeDisparar(14));
    EXPECT_TRUE(enemigo.debeDisparar(15));
    EXPECT_FALSE(enemigo.debeDisparar(16));
    EXPECT_TRUE(enemigo.debeDisparar(30));
}

// Prueba 29
TEST(NodrizaTest, ImpactosYDibujo) {
    Nodriza enemigo(Vector2D(10, 2));
    Grilla<char> pantalla(60, 20);

    enemigo.dibujar(pantalla);

    EXPECT_EQ(pantalla.at(10, 2), 'N');

    enemigo.recibirImpacto();
    enemigo.dibujar(pantalla);

    EXPECT_EQ(enemigo.getVidas(), 2);
    EXPECT_EQ(pantalla.at(10, 2), 'n');

    enemigo.recibirImpacto();

    EXPECT_EQ(enemigo.getVidas(), 1);
    EXPECT_EQ(enemigo.getSimbolo(), 'n');

    enemigo.recibirImpacto();

    EXPECT_TRUE(enemigo.estaDestruida());

    pantalla.at(10, 2) = ' ';
    enemigo.dibujar(pantalla);

    EXPECT_EQ(pantalla.at(10, 2), ' ');
}


// ========================================
// PRUEBAS DE NIVEL
// ========================================

// Prueba 30
TEST(NivelTest, NivelValido) {
    std::vector<std::string> descripcion(
        5, std::string(60, ' '));

    descripcion[0][10] = 'W';
    descripcion[1][20] = 'M';
    descripcion[2][30] = 'N';
    descripcion[4][15] = '#';

    Nivel nivel(descripcion);

    EXPECT_EQ(nivel.getEnemigos().size(), 3u);

    EXPECT_EQ(nivel.getBunkeres().at(15, 4), 3);
    EXPECT_EQ(nivel.getBunkeres().at(0, 0), 0);
}

// Prueba 31
TEST(NivelTest, CreacionDeEnemigos) {
    std::vector<std::string> descripcion(
        1, std::string(60, ' '));

    descripcion[0][10] = 'W';
    descripcion[0][20] = 'M';
    descripcion[0][30] = 'N';

    Nivel nivel(descripcion);

    const auto& enemigos = nivel.getEnemigos();

    ASSERT_EQ(enemigos.size(), 3u);

    EXPECT_EQ(enemigos[0]->getSimbolo(), 'W');
    EXPECT_EQ(enemigos[1]->getSimbolo(), 'M');
    EXPECT_EQ(enemigos[2]->getSimbolo(), 'N');

    EXPECT_EQ(enemigos[0]->getPosicion(),
              Vector2D(10, 0));

    EXPECT_EQ(enemigos[1]->getPosicion(),
              Vector2D(20, 0));

    EXPECT_EQ(enemigos[2]->getPosicion(),
              Vector2D(30, 0));
}

// Prueba 32
TEST(NivelTest, SinFilas) {
    std::vector<std::string> descripcion;

    try {
        Nivel nivel(descripcion);

        FAIL() << "Se esperaba invalid_argument";

    } catch (const std::invalid_argument& e) {

        EXPECT_STREQ(
            e.what(),
            "cantidad de filas invalida");
    }
}

// Prueba 33
TEST(NivelTest, DemasiadasFilas) {
    std::vector<std::string> descripcion(
        19, std::string(60, ' '));

    try {
        Nivel nivel(descripcion);

        FAIL() << "Se esperaba invalid_argument";

    } catch (const std::invalid_argument& e) {

        EXPECT_STREQ(
            e.what(),
            "cantidad de filas invalida");
    }
}

// Prueba 34
TEST(NivelTest, LargoDeFilaInvalido) {
    std::vector<std::string> descripcion(
        1, std::string(59, ' '));

    try {
        Nivel nivel(descripcion);

        FAIL() << "Se esperaba invalid_argument";

    } catch (const std::invalid_argument& e) {

        EXPECT_STREQ(
            e.what(),
            "fila de largo distinto a 60");
    }
}

// Prueba 35
TEST(NivelTest, CaracterDesconocido) {
    std::vector<std::string> descripcion(
        1, std::string(60, ' '));

    descripcion[0][10] = '?';

    try {
        Nivel nivel(descripcion);

        FAIL() << "Se esperaba invalid_argument";

    } catch (const std::invalid_argument& e) {

        EXPECT_STREQ(
            e.what(),
            "caracter desconocido en el nivel");
    }
}

// Prueba 36
TEST(NivelTest, NoCopiable) {
    EXPECT_FALSE(
        std::is_copy_constructible_v<Nivel>);

    EXPECT_FALSE(
        std::is_copy_assignable_v<Nivel>);

    EXPECT_TRUE(
        std::is_move_constructible_v<Nivel>);

    EXPECT_TRUE(
        std::is_move_assignable_v<Nivel>);
}

// Prueba 37
TEST(NivelTest, ConstructorMovimiento) {
    std::vector<std::string> descripcion(
        1, std::string(60, ' '));

    descripcion[0][10] = 'W';
    descripcion[0][20] = '#';

    Nivel original(descripcion);

    Nivel destino(std::move(original));

    ASSERT_EQ(destino.getEnemigos().size(), 1u);

    EXPECT_EQ(
        destino.getEnemigos()[0]->getSimbolo(),
        'W');

    EXPECT_EQ(
        destino.getBunkeres().at(20, 0), 3);

    EXPECT_EQ(original.getBunkeres().getAncho(), 0);
    EXPECT_EQ(original.getBunkeres().getAlto(), 0);
}

// Prueba 38
TEST(NivelTest, TransferenciaDeRecursos) {
    std::vector<std::string> descripcion(
        1, std::string(60, ' '));

    descripcion[0][10] = 'M';
    descripcion[0][20] = '#';

    Nivel nivel(descripcion);

    auto enemigos = nivel.extraerEnemigos();
    auto bunkeres = nivel.extraerBunkeres();

    ASSERT_EQ(enemigos.size(), 1u);

    EXPECT_EQ(enemigos[0]->getSimbolo(), 'M');

    EXPECT_EQ(bunkeres.at(20, 0), 3);

    EXPECT_EQ(nivel.getBunkeres().getAncho(), 0);
    EXPECT_EQ(nivel.getBunkeres().getAlto(), 0);
}