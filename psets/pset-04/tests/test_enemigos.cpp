#include <gtest/gtest.h>
#include "../src/enemigo_raso.h"
#include "../src/enemigo_zigzag.h"
#include "../src/nodriza.h"
#include "../src/patrulla.h"

#include <type_traits>

TEST(EnemigoRaso, AvanzaCadaDiezCuadros) {
    EnemigoRaso raso(Vector2D(5, 0), 60);
    for (int i = 0; i < 9; i++) {
        raso.mover(i);
    }
    EXPECT_EQ(raso.getPosicion(), Vector2D(5, 0));
    raso.mover(9);
    EXPECT_EQ(raso.getPosicion(), Vector2D(6, 0));
}

TEST(EnemigoRaso, RebotaEnElBorde) {
    EnemigoRaso raso(Vector2D(59, 0), 60);
    for (int i = 0; i < 10; i++) {
        raso.mover(i);
    }
    EXPECT_EQ(raso.getPosicion(), Vector2D(59, 1));
}

TEST(EnemigoZigzag, AvanzaCadaCincoCuadros) {
    EnemigoZigzag zigzag(Vector2D(5, 0), 60);
    for (int i = 0; i < 4; i++) {
        zigzag.mover(i);
    }
    EXPECT_EQ(zigzag.getPosicion(), Vector2D(5, 0));
    zigzag.mover(4);
    EXPECT_EQ(zigzag.getPosicion(), Vector2D(6, 0));
}

TEST(EnemigoZigzag, CambiaDireccionTrasCuatroAvances) {
    EnemigoZigzag zigzag(Vector2D(5, 0), 60);
    for (int avance = 0; avance < 4; avance++) {
        for (int cuadro = 0; cuadro < 5; cuadro++) {
            zigzag.mover(avance * 5 + cuadro);
        }
    }
    EXPECT_EQ(zigzag.getPosicion(), Vector2D(9, 1));
}

TEST(EnemigoZigzag, EnElBordeCambiaDeDireccionSinAvanzar) {
    EnemigoZigzag zigzag(Vector2D(58, 0), 60);
    for (int i = 1; i <= 5; i++) zigzag.mover(i);
    EXPECT_EQ(zigzag.getPosicion(), Vector2D(59, 0));
    for (int i = 6; i <= 10; i++) zigzag.mover(i);
    EXPECT_EQ(zigzag.getPosicion(), Vector2D(59, 0));  // se dio vuelta sin avanzar ni bajar
    for (int i = 11; i <= 15; i++) zigzag.mover(i);
    EXPECT_EQ(zigzag.getPosicion(), Vector2D(58, 0));
}

TEST(Nodriza, AvanzaCadaTresCuadrosYRebotaSinBajar) {
    Nodriza nodriza(Vector2D(58, 5), 60);
    for (int i = 1; i <= 3; i++) nodriza.mover(i);
    EXPECT_EQ(nodriza.getPosicion(), Vector2D(59, 5));
    for (int i = 4; i <= 6; i++) nodriza.mover(i);
    EXPECT_EQ(nodriza.getPosicion(), Vector2D(58, 5));  // rebota y avanza al otro lado
}

TEST(Nodriza, DisparaCadaQuinceCuadrosYCambiaDeDibujo) {
    Nodriza nodriza(Vector2D(2, 1), 60);
    EXPECT_TRUE(nodriza.disparaEnCuadro(15));
    EXPECT_FALSE(nodriza.disparaEnCuadro(14));
    EXPECT_EQ(nodriza.getPuntos(), 100);

    Grilla<char> pantalla(60, 20);
    nodriza.dibujar(pantalla);
    EXPECT_EQ(pantalla.at(2, 1), 'N');
    nodriza.recibirImpacto();
    nodriza.dibujar(pantalla);
    EXPECT_EQ(pantalla.at(2, 1), 'n');
}

TEST(EnemigoRaso, DisparaSegunSuColumnaInicial) {
    EnemigoRaso raso(Vector2D(20, 0), 60);
    EXPECT_TRUE(raso.disparaEnCuadro(40));
    EXPECT_FALSE(raso.disparaEnCuadro(41));
}

TEST(Patrulla, RecorreSuTramoYBajaAlVolver) {
    Patrulla patrulla(Vector2D(0, 2), 60);
    int cuadro = 0;
    auto avanzar = [&](int cuadros) {
        for (int i = 0; i < cuadros; i++) patrulla.mover(++cuadro);
    };
    avanzar(32);
    EXPECT_EQ(patrulla.getPosicion(), Vector2D(8, 2));   // fin del tramo
    avanzar(4);
    EXPECT_EQ(patrulla.getPosicion(), Vector2D(7, 2));   // ya vuelve
    avanzar(28);
    EXPECT_EQ(patrulla.getPosicion(), Vector2D(0, 2));
    avanzar(4);
    EXPECT_EQ(patrulla.getPosicion(), Vector2D(0, 3));   // vuelta completa: baja
}

TEST(Patrulla, SeDaVueltaEnElBordeDelCampo) {
    Patrulla patrulla(Vector2D(55, 0), 60);
    for (int i = 1; i <= 16; i++) patrulla.mover(i);
    EXPECT_EQ(patrulla.getPosicion(), Vector2D(59, 0));
    for (int i = 17; i <= 20; i++) patrulla.mover(i);
    EXPECT_EQ(patrulla.getPosicion(), Vector2D(58, 0));
}

TEST(Jerarquia, LasBasesSonAbstractas) {
    EXPECT_TRUE(std::is_abstract_v<Dibujable>);
    EXPECT_TRUE(std::is_abstract_v<Colisionable>);
    EXPECT_TRUE(std::is_abstract_v<Entidad>);
    EXPECT_TRUE(std::is_abstract_v<Enemigo>);
    EXPECT_TRUE(std::has_virtual_destructor_v<Entidad>);
}
