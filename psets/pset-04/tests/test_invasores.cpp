#include <gtest/gtest.h>

#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "enemigos.h"
#include "grilla.h"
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

TEST(EnemigosTest, RasoAvanzaYBajaEnBorde) {
    EnemigoRaso raso(Vector2D(59, 2));
    raso.actualizar(10); // Toca borde derecho: baja a y=3 e invierte direccion
    EXPECT_EQ(raso.posicion(), Vector2D(59, 3));
    raso.actualizar(20); // Ahora avanza hacia la izquierda
    EXPECT_EQ(raso.posicion(), Vector2D(58, 3));
}

TEST(EnemigosTest, ZigzagCambiaDireccionTrasCuatroPasos) {
    EnemigoZigzag zigzag(Vector2D(10, 1));
    zigzag.actualizar(5);
    zigzag.actualizar(10);
    zigzag.actualizar(15);
    zigzag.actualizar(20);
    EXPECT_EQ(zigzag.posicion(), Vector2D(14, 1));
    zigzag.actualizar(25); // Tras 4 avances, baja e invierte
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
    nodriza.actualizar(3); // Rebota en borde derecho sin bajar
    EXPECT_EQ(nodriza.posicion(), Vector2D(58, 0));

    nodriza.dibujar(pantalla);
    EXPECT_EQ(pantalla.at(58, 0), 'n');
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