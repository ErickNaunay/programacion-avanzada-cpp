// tests/test_grilla.cpp
#include <gtest/gtest.h>
#include "../src/grilla.h"

TEST(Grilla, LeerYEscribir) {
    Grilla<int> g(3, 2);
    g.at(1, 1) = 42;
    EXPECT_EQ(g.at(1, 1), 42);
}

TEST(Grilla, FueraDeRangoLanza) {
    Grilla<int> g(3, 2);
    EXPECT_THROW(g.at(3, 0), std::out_of_range);
    EXPECT_THROW(g.at(0, 2), std::out_of_range);
    EXPECT_THROW(g.at(-1, 0), std::out_of_range);
}

TEST(Grilla, DimensionesInvalidasLanza) {
    EXPECT_THROW(Grilla<int>(0, 5), std::invalid_argument);
    EXPECT_THROW(Grilla<int>(5, -1), std::invalid_argument);
}

TEST(Grilla, MoverDejaOrigenVacio) {
    Grilla<int> origen(2, 2);
    origen.at(0, 0) = 9;
    Grilla<int> destino = std::move(origen);
    EXPECT_EQ(destino.at(0, 0), 9);
    EXPECT_EQ(origen.getAncho(), 0);
    EXPECT_EQ(origen.getAlto(), 0);
}