#include <gtest/gtest.h>
#include "../src/arma.h"
#include "../src/marcador.h"

TEST(Arma, CadenciaMenorQueUnoLanza) {
    EXPECT_THROW(Arma(0), std::invalid_argument);
    EXPECT_THROW(Arma(-3), std::invalid_argument);
}

TEST(Arma, RespetaLaCadencia) {
    Arma arma(5);
    EXPECT_TRUE(arma.disparar(10));
    EXPECT_FALSE(arma.disparar(11));
    EXPECT_FALSE(arma.disparar(14));
    EXPECT_TRUE(arma.disparar(15));  // desde c + 5
}

TEST(Arma, CambioInvalidoNoCambiaLaCadencia) {
    Arma arma(5);
    EXPECT_THROW(arma.setCadencia(0), std::invalid_argument);
    EXPECT_EQ(arma.getCadencia(), 5);
    arma.setCadencia(2);
    EXPECT_EQ(arma.getCadencia(), 2);
}

TEST(Marcador, PuntosNegativosLanzaSinCambiar) {
    Marcador marcador;
    marcador.sumar(30);
    EXPECT_THROW(marcador.sumar(-5), std::invalid_argument);
    EXPECT_EQ(marcador.getPuntos(), 30);
}

TEST(Marcador, MejorPuntaje) {
    Marcador marcador;
    EXPECT_FALSE(marcador.mejorPuntaje().has_value());
    marcador.sumar(40);
    marcador.terminarPartida();
    marcador.reiniciar();
    marcador.sumar(120);
    marcador.terminarPartida();
    marcador.reiniciar();
    marcador.sumar(10);
    marcador.terminarPartida();
    ASSERT_TRUE(marcador.mejorPuntaje().has_value());
    EXPECT_EQ(*marcador.mejorPuntaje(), 120);
    EXPECT_EQ(marcador.partidasTerminadas(), 3);
}
