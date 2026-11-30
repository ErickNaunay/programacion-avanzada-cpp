#include <gtest/gtest.h>

#include "nave_jugador.h"
#include "proyectil.h"

TEST(NaveJugador, EmpiezaEnSuPosicionConTresVidas) {
    NaveJugador nave;
    EXPECT_EQ(nave.getPosicion(), Vector2D(30, 19));
    EXPECT_EQ(nave.getVidas(), 3);
    EXPECT_EQ(nave.simbolo(), 'A');
}

TEST(NaveJugador, NoSaleDelCampo) {
    NaveJugador nave;
    for (int i = 0; i < 100; i++) {
        nave.moverIzquierda();
    }
    EXPECT_EQ(nave.getPosicion(), Vector2D(0, 19));
    for (int i = 0; i < 100; i++) {
        nave.moverDerecha();
    }
    EXPECT_EQ(nave.getPosicion(), Vector2D(59, 19));
}

TEST(NaveJugador, DisparaArribaDeLaNaveConCadencia) {
    NaveJugador nave;
    auto disparo = nave.disparar(0);
    ASSERT_TRUE(disparo.has_value());
    EXPECT_EQ(disparo.value(), Vector2D(30, 18));
    EXPECT_FALSE(nave.disparar(4).has_value());
    EXPECT_TRUE(nave.disparar(5).has_value());
}

TEST(NaveJugador, ReiniciarVuelveAlInicio) {
    NaveJugador nave;
    nave.moverDerecha();
    nave.recibirImpacto();
    nave.disparar(50);
    nave.reiniciar();
    EXPECT_EQ(nave.getPosicion(), Vector2D(30, 19));
    EXPECT_EQ(nave.getVidas(), 3);
    EXPECT_TRUE(nave.disparar(0).has_value());
}

TEST(Proyectil, ElDeLaNaveSubeYElEnemigoBaja) {
    Proyectil deLaNave(Vector2D(10, 18), true);
    Proyectil enemigo(Vector2D(10, 2), false);
    deLaNave.mover();
    enemigo.mover();
    EXPECT_EQ(deLaNave.getPosicion(), Vector2D(10, 17));
    EXPECT_EQ(enemigo.getPosicion(), Vector2D(10, 3));
    EXPECT_EQ(deLaNave.simbolo(), '|');
    EXPECT_EQ(enemigo.simbolo(), '!');
}

TEST(Proyectil, UnImpactoLoDestruye) {
    Proyectil proyectil(Vector2D(0, 0), true);
    EXPECT_FALSE(proyectil.estaDestruida());
    proyectil.recibirImpacto();
    EXPECT_TRUE(proyectil.estaDestruida());
}
