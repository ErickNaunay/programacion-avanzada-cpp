#include <gtest/gtest.h>

#include <stdexcept>
#include <utility>

#include "grilla.h"

TEST(Grilla, EmpiezaConElValorInicial) {
    Grilla<char> pantalla(60, 20, ' ');
    EXPECT_EQ(pantalla.getAncho(), 60);
    EXPECT_EQ(pantalla.getAlto(), 20);
    EXPECT_EQ(pantalla.at(0, 0), ' ');
    EXPECT_EQ(pantalla.at(59, 19), ' ');
}

TEST(Grilla, LeeYEscribe) {
    Grilla<int> bunkeres(60, 20, 0);
    bunkeres.at(10, 5) = 3;
    bunkeres.at(59, 19) = 1;
    EXPECT_EQ(bunkeres.at(10, 5), 3);
    EXPECT_EQ(bunkeres.at(59, 19), 1);
    EXPECT_EQ(bunkeres.at(11, 5), 0);
}

TEST(Grilla, FueraDeRangoLanza) {
    Grilla<char> pantalla(60, 20, ' ');
    EXPECT_THROW(pantalla.at(-1, 0), std::out_of_range);
    EXPECT_THROW(pantalla.at(60, 0), std::out_of_range);
    EXPECT_THROW(pantalla.at(0, -1), std::out_of_range);
    EXPECT_THROW(pantalla.at(0, 20), std::out_of_range);
}

TEST(Grilla, DimensionesInvalidasLanzan) {
    EXPECT_THROW(Grilla<int>(0, 20), std::invalid_argument);
    EXPECT_THROW(Grilla<int>(60, 0), std::invalid_argument);
    EXPECT_THROW(Grilla<int>(-5, 20), std::invalid_argument);
}

TEST(Grilla, ConstructorDeMovimientoVaciaElOrigen) {
    Grilla<int> origen(4, 3, 7);
    Grilla<int> destino(std::move(origen));
    EXPECT_TRUE(origen.vacia());
    EXPECT_EQ(origen.getAncho(), 0);
    EXPECT_EQ(origen.getAlto(), 0);
    EXPECT_EQ(destino.getAncho(), 4);
    EXPECT_EQ(destino.at(3, 2), 7);
}

TEST(Grilla, AsignacionDeMovimientoVaciaElOrigen) {
    Grilla<char> origen(4, 3, 'x');
    Grilla<char> destino(1, 1, ' ');
    destino = std::move(origen);
    EXPECT_TRUE(origen.vacia());
    EXPECT_EQ(destino.getAncho(), 4);
    EXPECT_EQ(destino.getAlto(), 3);
    EXPECT_EQ(destino.at(2, 1), 'x');
}

TEST(Grilla, RellenarCambiaTodasLasCeldas) {
    Grilla<char> pantalla(3, 2, 'a');
    pantalla.rellenar('.');
    for (int y = 0; y < 2; y++) {
        for (int x = 0; x < 3; x++) {
            EXPECT_EQ(pantalla.at(x, y), '.');
        }
    }
}
