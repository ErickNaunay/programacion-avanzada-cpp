#include <gtest/gtest.h>
#include "../src/enemigo_raso.h"
#include "../src/enemigo_zigzag.h"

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
