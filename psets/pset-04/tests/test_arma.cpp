#include <gtest/gtest.h>

#include <stdexcept>

#include "arma.h"

TEST(Arma, ElPrimerDisparoSiempreSePermite) {
    Arma arma(5);
    EXPECT_TRUE(arma.disparar(0));
}

TEST(Arma, RespetaLaCadencia) {
    Arma arma(5);
    EXPECT_TRUE(arma.disparar(10));
    EXPECT_FALSE(arma.disparar(11));
    EXPECT_FALSE(arma.disparar(14));
    EXPECT_TRUE(arma.disparar(15));
    EXPECT_FALSE(arma.disparar(19));
    EXPECT_TRUE(arma.disparar(20));
}

TEST(Arma, CadenciaInvalidaLanzaSinCambiar) {
    Arma arma(5);
    EXPECT_THROW(arma.setCadencia(0), std::invalid_argument);
    EXPECT_THROW(arma.setCadencia(-3), std::invalid_argument);
    EXPECT_EQ(arma.getCadencia(), 5);
    EXPECT_THROW(Arma(0), std::invalid_argument);
    arma.setCadencia(1);
    EXPECT_EQ(arma.getCadencia(), 1);
}

TEST(Arma, ReiniciarOlvidaElUltimoDisparo) {
    Arma arma(5);
    EXPECT_TRUE(arma.disparar(100));
    arma.reiniciar();
    EXPECT_TRUE(arma.disparar(0));
}
