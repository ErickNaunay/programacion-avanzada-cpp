#include <gtest/gtest.h>

#include <stdexcept>

#include "marcador.h"

TEST(Marcador, SumaPuntos) {
    Marcador marcador;
    marcador.sumar(10);
    marcador.sumar(100);
    EXPECT_EQ(marcador.getPuntos(), 110);
}

TEST(Marcador, PuntosNegativosLanzanSinCambiar) {
    Marcador marcador;
    marcador.sumar(20);
    EXPECT_THROW(marcador.sumar(-5), std::invalid_argument);
    EXPECT_EQ(marcador.getPuntos(), 20);
}

TEST(Marcador, MejorPuntajeVacioSinPartidas) {
    Marcador marcador;
    EXPECT_FALSE(marcador.mejorPuntaje().has_value());
}

TEST(Marcador, MejorPuntajeEsElMaximo) {
    Marcador marcador;
    marcador.sumar(40);
    marcador.terminarPartida();
    marcador.reiniciar();
    marcador.sumar(460);
    marcador.terminarPartida();
    marcador.reiniciar();
    marcador.sumar(120);
    marcador.terminarPartida();
    ASSERT_TRUE(marcador.mejorPuntaje().has_value());
    EXPECT_EQ(marcador.mejorPuntaje().value(), 460);
    EXPECT_EQ(marcador.partidasTerminadas(), 3);
}
