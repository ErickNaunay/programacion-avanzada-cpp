#include <sstream>
#include <gtest/gtest.h>
#include "vector2d.h"
#include <sstream>
#include <gtest/gtest.h>
#include <stdexcept>
#include <vector>
#include <string>
#include "vector2d.h"
#include "grilla.h"
#include "entidad.h"
#include "nivel.h"
#include "nave.h"
#include "proyectil.h"
#include "enemigos.h"

TEST(Vector2D, SumaVectores) {
    Vector2D a(10, 5);
    Vector2D b(2, 3);

    Vector2D resultado = a + b;

    EXPECT_EQ(resultado.getX(), 12);
    EXPECT_EQ(resultado.getY(), 8);
}

TEST(Vector2D, VectoresIguales) {
    Vector2D a(4, 7);
    Vector2D b(4, 7);

    EXPECT_TRUE(a == b);
}

TEST(Vector2D, VectoresDiferentes) {
    Vector2D a(4, 7);
    Vector2D b(4, 8);

    EXPECT_FALSE(a == b);
}

TEST(Vector2D, ImprimirVector) {
    Vector2D vector(3, 9);

    std::ostringstream salida;
    salida << vector;

    EXPECT_EQ(salida.str(), "(3, 9)");
}

TEST(Grilla, LeerYEscribir) {
    Grilla<int> grilla(5, 4);

    grilla.at(2, 1) = 25;

    EXPECT_EQ(grilla.at(2, 1), 25);
}

TEST(Grilla, FueraDeRango) {
    Grilla<int> grilla(5, 4);

    EXPECT_THROW(grilla.at(5, 0), std::out_of_range);
    EXPECT_THROW(grilla.at(-1, 0), std::out_of_range);
}

TEST(Grilla, DimensionesInvalidas) {
    EXPECT_THROW(Grilla<int>(0, 5), std::invalid_argument);
    EXPECT_THROW(Grilla<int>(5, -1), std::invalid_argument);
}

TEST(Grilla, MovimientoDejaOrigenVacio) {
    Grilla<int> original(3, 3);
    original.at(1, 1) = 50;

    Grilla<int> destino(std::move(original));

    EXPECT_EQ(destino.at(1, 1), 50);
    EXPECT_EQ(original.getAncho(), 0);
    EXPECT_EQ(original.getAlto(), 0);
}

TEST(Grilla, AsignacionPorMovimiento) {
    Grilla<int> original(2, 2);
    original.at(0, 0) = 30;

    Grilla<int> destino(4, 4);
    destino = std::move(original);

    EXPECT_EQ(destino.at(0, 0), 30);
    EXPECT_EQ(original.getAncho(), 0);
    EXPECT_EQ(original.getAlto(), 0);
}

TEST(Enemigos, RasoSeMueveCadaDiezCuadros) {
    EnemigoRaso enemigo(Vector2D(10, 5));

    enemigo.mover(9);
    EXPECT_EQ(enemigo.getPosicion(), Vector2D(10, 5));

    enemigo.mover(10);
    EXPECT_EQ(enemigo.getPosicion(), Vector2D(11, 5));
}

TEST(Enemigos, RasoRebotaEnElBordeBajando) {
    EnemigoRaso enemigo(Vector2D(59, 5));

    enemigo.mover(10);

    EXPECT_EQ(enemigo.getPosicion(), Vector2D(59, 6));

    enemigo.mover(20);

    EXPECT_EQ(enemigo.getPosicion(), Vector2D(58, 6));
}

TEST(Enemigos, ZigzagCambiaDireccionCadaCuatroAvances) {
    EnemigoZigzag enemigo(Vector2D(10, 5));

    enemigo.mover(5);
    enemigo.mover(10);
    enemigo.mover(15);
    enemigo.mover(20);

    EXPECT_EQ(enemigo.getPosicion(), Vector2D(14, 6));

    enemigo.mover(25);

    EXPECT_EQ(enemigo.getPosicion(), Vector2D(13, 6));
}

TEST(Enemigos, ZigzagRebotaEnElBorde) {
    EnemigoZigzag enemigo(Vector2D(59, 5));

    enemigo.mover(5);

    EXPECT_EQ(enemigo.getPosicion(), Vector2D(59, 5));

    enemigo.mover(10);

    EXPECT_EQ(enemigo.getPosicion(), Vector2D(58, 5));
}

TEST(Enemigos, NodrizaSeMueveCadaTresCuadros) {
    Nodriza enemigo(Vector2D(10, 5));

    enemigo.mover(2);
    EXPECT_EQ(enemigo.getPosicion(), Vector2D(10, 5));

    enemigo.mover(3);
    EXPECT_EQ(enemigo.getPosicion(), Vector2D(11, 5));
}

TEST(Enemigos, NodrizaRebotaEnElBorde) {
    Nodriza enemigo(Vector2D(59, 5));

    enemigo.mover(3);

    EXPECT_EQ(enemigo.getPosicion(), Vector2D(58, 5));
}

TEST(Enemigos, NodrizaCambiaDeSimbolo) {
    Nodriza enemigo(Vector2D(10, 5));

    EXPECT_EQ(enemigo.getSimbolo(), 'N');

    enemigo.recibirImpacto(1);

    EXPECT_EQ(enemigo.getSimbolo(), 'n');
}

TEST(Nivel, SinFilasLanza) {
    std::vector<std::string> filas;

    EXPECT_THROW(
        { Nivel nivel(filas); },
        std::invalid_argument
    );
}

TEST(Nivel, DemasiadasFilasLanza) {
    std::vector<std::string> filas(19, std::string(60, ' '));

    EXPECT_THROW(
        { Nivel nivel(filas); },
        std::invalid_argument
    );
}

TEST(Nivel, LargoIncorrectoLanza) {
    std::vector<std::string> filas = {
        std::string(59, ' ')
    };

    EXPECT_THROW(
        { Nivel nivel(filas); },
        std::invalid_argument
    );
}

TEST(Nivel, CaracterDesconocidoLanza) {
    std::vector<std::string> filas = {
        std::string(59, ' ') + '?'
    };

    EXPECT_THROW(
        { Nivel nivel(filas); },
        std::invalid_argument
    );
}

TEST(Arma, RespetaCadencia) {
    Arma arma(5);

    EXPECT_TRUE(arma.disparar(1));
    EXPECT_FALSE(arma.disparar(2));
    EXPECT_FALSE(arma.disparar(5));
    EXPECT_TRUE(arma.disparar(6));
}

TEST(Arma, NoPermiteCadenciaCero) {
    EXPECT_THROW(Arma arma(0), std::invalid_argument);
}

TEST(Arma, CadenciaInvalidaNoModifica) {
    Arma arma(5);

    EXPECT_THROW(
        arma.setCadencia(0),
        std::invalid_argument
    );

    EXPECT_EQ(arma.getCadencia(), 5);
}

TEST(NaveJugador, PosicionInicialYVidas) {
    NaveJugador nave;

    EXPECT_EQ(nave.getPosicion(), Vector2D(30, 19));
    EXPECT_EQ(nave.getVidas(), 3);
}

TEST(NaveJugador, NoSaleDelCampo) {
    NaveJugador nave;

    for (int i = 0; i < 50; i++) {
        nave.moverIzquierda();
    }

    EXPECT_EQ(nave.getPosicion().getX(), 0);

    for (int i = 0; i < 60; i++) {
        nave.moverDerecha();
    }

    EXPECT_EQ(nave.getPosicion().getX(), 59);
}

TEST(NaveJugador, PierdeVidasAlRecibirImpacto) {
    NaveJugador nave;

    nave.recibirImpacto(1);

    EXPECT_EQ(nave.getVidas(), 2);
}


TEST(Proyectil, JugadorSubeUnaFila) {
    Proyectil proyectil(
        Vector2D(10, 10),
        TipoProyectil::Jugador
    );

    proyectil.actualizar();

    EXPECT_EQ(proyectil.getPosicion(), Vector2D(10, 9));
}

TEST(Proyectil, EnemigoBajaUnaFila) {
    Proyectil proyectil(
        Vector2D(10, 10),
        TipoProyectil::Enemigo
    );

    proyectil.actualizar();

    EXPECT_EQ(proyectil.getPosicion(), Vector2D(10, 11));
}

TEST(Proyectil, DetectaSalidaDelCampo) {
    Proyectil proyectil(
        Vector2D(10, 0),
        TipoProyectil::Jugador
    );

    proyectil.actualizar();

    EXPECT_TRUE(proyectil.estaFueraDelCampo());
}

TEST(Proyectil, IdentificaPropietario) {
    Proyectil jugador(
        Vector2D(10, 10),
        TipoProyectil::Jugador
    );

    Proyectil enemigo(
        Vector2D(10, 10),
        TipoProyectil::Enemigo
    );

    EXPECT_TRUE(jugador.esDelJugador());
    EXPECT_FALSE(enemigo.esDelJugador());
}

