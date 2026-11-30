#include <gtest/gtest.h>

#include <memory>
#include <type_traits>
#include <vector>

#include "bombardero.h"
#include "enemigos.h"

TEST(Jerarquia, InterfacesYBasesSonAbstractas) {
    EXPECT_TRUE(std::is_abstract_v<Dibujable>);
    EXPECT_TRUE(std::is_abstract_v<Colisionable>);
    EXPECT_TRUE(std::is_abstract_v<Entidad>);
    EXPECT_TRUE(std::is_abstract_v<Enemigo>);
}

TEST(EnemigoRaso, AvanzaCadaDiezCuadros) {
    EnemigoRaso raso(Vector2D(5, 2));
    for (int cuadro = 1; cuadro <= 9; cuadro++) {
        raso.mover(cuadro);
    }
    EXPECT_EQ(raso.getPosicion(), Vector2D(5, 2));
    raso.mover(10);
    EXPECT_EQ(raso.getPosicion(), Vector2D(6, 2));
}

TEST(EnemigoRaso, EnElBordeBajaYCambiaDeDireccion) {
    EnemigoRaso raso(Vector2D(59, 2));
    raso.mover(10);
    EXPECT_EQ(raso.getPosicion(), Vector2D(59, 3));
    raso.mover(20);
    EXPECT_EQ(raso.getPosicion(), Vector2D(58, 3));
}

TEST(EnemigoRaso, DisparaSegunSuColumnaInicial) {
    EnemigoRaso raso(Vector2D(20, 0));
    EXPECT_FALSE(raso.debeDisparar(39));
    EXPECT_TRUE(raso.debeDisparar(40));
    EXPECT_TRUE(raso.debeDisparar(100));
    EXPECT_EQ(raso.puntos(), 10);
}

TEST(EnemigoZigzag, CuatroAvancesBajaYCambiaDeDireccion) {
    EnemigoZigzag zigzag(Vector2D(10, 1));
    zigzag.mover(5);
    zigzag.mover(10);
    zigzag.mover(15);
    EXPECT_EQ(zigzag.getPosicion(), Vector2D(13, 1));
    zigzag.mover(20);
    EXPECT_EQ(zigzag.getPosicion(), Vector2D(14, 2));
    zigzag.mover(25);
    EXPECT_EQ(zigzag.getPosicion(), Vector2D(13, 2));
    EXPECT_FALSE(zigzag.debeDisparar(60));
}

TEST(EnemigoZigzag, EnElBordeCambiaSinAvanzarNiBajar) {
    EnemigoZigzag zigzag(Vector2D(58, 1));
    zigzag.mover(5);
    EXPECT_EQ(zigzag.getPosicion(), Vector2D(59, 1));
    zigzag.mover(10);
    EXPECT_EQ(zigzag.getPosicion(), Vector2D(59, 1));
    zigzag.mover(15);
    zigzag.mover(20);
    zigzag.mover(25);
    EXPECT_EQ(zigzag.getPosicion(), Vector2D(56, 1));
    zigzag.mover(30);
    EXPECT_EQ(zigzag.getPosicion(), Vector2D(55, 2));
}

TEST(Nodriza, RebotaEnElBordeSinBajar) {
    Nodriza nodriza(Vector2D(58, 0));
    nodriza.mover(1);
    nodriza.mover(2);
    EXPECT_EQ(nodriza.getPosicion(), Vector2D(58, 0));
    nodriza.mover(3);
    EXPECT_EQ(nodriza.getPosicion(), Vector2D(59, 0));
    nodriza.mover(6);
    EXPECT_EQ(nodriza.getPosicion(), Vector2D(58, 0));
    EXPECT_TRUE(nodriza.debeDisparar(15));
    EXPECT_FALSE(nodriza.debeDisparar(16));
}

TEST(Nodriza, SeDibujaDistintoDespuesDelPrimerImpacto) {
    Nodriza nodriza(Vector2D(3, 1));
    Grilla<char> pantalla(60, 20, ' ');
    nodriza.dibujar(pantalla);
    EXPECT_EQ(pantalla.at(3, 1), 'N');
    nodriza.recibirImpacto();
    nodriza.dibujar(pantalla);
    EXPECT_EQ(pantalla.at(3, 1), 'n');
    nodriza.recibirImpacto();
    EXPECT_FALSE(nodriza.estaDestruida());
    nodriza.recibirImpacto();
    EXPECT_TRUE(nodriza.estaDestruida());
}

TEST(Bombardero, AceleraDespuesDelPrimerImpacto) {
    Bombardero bombardero(Vector2D(10, 1));
    bombardero.mover(4);
    EXPECT_EQ(bombardero.getPosicion(), Vector2D(10, 1));
    bombardero.mover(8);
    EXPECT_EQ(bombardero.getPosicion(), Vector2D(11, 1));
    bombardero.recibirImpacto();
    bombardero.mover(12);
    EXPECT_EQ(bombardero.getPosicion(), Vector2D(12, 1));
}

TEST(Enemigo, PolimorfismoDesdeLaBase) {
    std::vector<std::unique_ptr<Enemigo>> enemigos;
    enemigos.push_back(std::make_unique<EnemigoRaso>(Vector2D(0, 0)));
    enemigos.push_back(std::make_unique<EnemigoZigzag>(Vector2D(1, 0)));
    enemigos.push_back(std::make_unique<Nodriza>(Vector2D(2, 0)));
    enemigos.push_back(std::make_unique<Bombardero>(Vector2D(3, 0)));
    Grilla<char> pantalla(60, 20, ' ');
    int total = 0;
    for (const auto& enemigo : enemigos) {
        total += enemigo->puntos();
        enemigo->dibujar(pantalla);
    }
    EXPECT_EQ(total, 180);
    EXPECT_EQ(pantalla.at(0, 0), 'W');
    EXPECT_EQ(pantalla.at(1, 0), 'M');
    EXPECT_EQ(pantalla.at(2, 0), 'N');
    EXPECT_EQ(pantalla.at(3, 0), 'B');
}
