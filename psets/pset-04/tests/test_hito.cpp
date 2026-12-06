#include <gtest/gtest.h>

#include <sstream>
#include <string>
#include <thread>
#include <vector>

#include "cola_comandos.h"
#include "entidades.h"
#include "grilla.h"
#include "juego.h"
#include "nivel.h"
#include "oleadas.h"
#include "vector2d.h"

TEST(Vector2D, SumaCoordenadas) {
    Vector2D resultado = Vector2D(3, 4) + Vector2D(-1, 5);

    EXPECT_EQ(resultado, Vector2D(2, 9));
}

TEST(Vector2D, ComparaCoordenadas) {
    EXPECT_TRUE(Vector2D(2, 3) == Vector2D(2, 3));
    EXPECT_FALSE(Vector2D(2, 3) == Vector2D(3, 2));
}

TEST(Vector2D, ImprimeCoordenadas) {
    std::ostringstream salida;
    salida << Vector2D(7, 11);

    EXPECT_EQ(salida.str(), "(7, 11)");
}

TEST(Grilla, LeeYEscribeUnaCelda) {
    Grilla<int> grilla(4, 3);
    grilla.at(2, 1) = 9;

    EXPECT_EQ(grilla.at(2, 1), 9);
}

TEST(Grilla, RechazaDimensionesYPosicionesInvalidas) {
    EXPECT_THROW(Grilla<int>(0, 4), std::invalid_argument);
    Grilla<int> grilla(2, 2);
    EXPECT_THROW(grilla.at(2, 0), std::out_of_range);
}

TEST(Grilla, MoverDejaVacioElOrigen) {
    Grilla<int> origen(2, 2);
    origen.at(1, 1) = 8;
    Grilla<int> destino(std::move(origen));

    EXPECT_TRUE(origen.vacia());
    EXPECT_EQ(destino.at(1, 1), 8);
}

TEST(EnemigoRaso, BajaYCambiaDireccionEnElBorde) {
    EnemigoRaso enemigo(Vector2D(59, 4));
    enemigo.avanzar(10);

    EXPECT_EQ(enemigo.posicion(), Vector2D(59, 5));
    enemigo.avanzar(20);
    EXPECT_EQ(enemigo.posicion(), Vector2D(58, 5));
}

TEST(EnemigoZigzag, BajaTrasCuatroAvances) {
    EnemigoZigzag enemigo(Vector2D(10, 2));
    enemigo.avanzar(5);
    enemigo.avanzar(10);
    enemigo.avanzar(15);
    enemigo.avanzar(20);

    EXPECT_EQ(enemigo.posicion(), Vector2D(14, 3));
}

TEST(Nivel, RechazaCantidadDeFilasInvalida) {
    std::vector<std::string> vacio;

    EXPECT_THROW({ Nivel nivel(vacio); }, std::invalid_argument);
}

TEST(Nivel, RechazaFilasDeOtroLargo) {
    std::vector<std::string> descripcion = {"W"};

    EXPECT_THROW({ Nivel nivel(descripcion); }, std::invalid_argument);
}

TEST(Nivel, RechazaCaracterDesconocido) {
    std::string fila(60, ' ');
    fila[4] = 'X';
    std::vector<std::string> descripcion = {fila};

    EXPECT_THROW({ Nivel nivel(descripcion); }, std::invalid_argument);
}

TEST(Arma, RespetaCadenciaYRechazaValoresInvalidos) {
    Arma arma;
    EXPECT_TRUE(arma.disparar(0));
    EXPECT_FALSE(arma.disparar(4));
    EXPECT_TRUE(arma.disparar(5));
    EXPECT_THROW(arma.cambiarCadencia(0), std::invalid_argument);
    EXPECT_EQ(arma.getCadencia(), 5);
}

TEST(Juego, ProyectilDestruyeEnemigoYSumaPuntos) {
    std::vector<std::string> filas(16, std::string(60, ' '));
    filas[15][30] = 'W';
    Juego juego({filas});

    juego.aplicarTecla(' ');
    juego.avanzarCuadro();
    juego.avanzarCuadro();
    juego.avanzarCuadro();

    EXPECT_EQ(juego.getPuntos(), 10);
    EXPECT_TRUE(juego.haGanado());
}

TEST(Juego, ProyectilEnemigoQuitaUnaVida) {
    std::vector<std::string> filas(18, std::string(60, ' '));
    filas[17][30] = 'W';
    Juego juego({filas});

    juego.aplicarTecla('d');
    juego.aplicarTecla('d');
    juego.aplicarTecla('d');
    for (int i = 0; i < 31; i++) {
        juego.avanzarCuadro();
    }
    EXPECT_EQ(juego.getVidas(), 2);
}

TEST(Juego, PasaALaSiguienteOleadaConLaMismaNave) {
    std::vector<std::string> primera(16, std::string(60, ' '));
    primera[15][30] = 'W';
    std::vector<std::string> segunda(1, std::string(60, ' '));
    segunda[0][10] = 'M';
    Juego juego({primera, segunda});
    juego.aplicarTecla(' ');
    for (int i = 0; i < 3; i++) juego.avanzarCuadro();

    EXPECT_EQ(juego.getOleada(), 2);
    EXPECT_EQ(juego.getPuntos(), 10);
    EXPECT_EQ(juego.getVidas(), 3);
    EXPECT_EQ(juego.posicionNave(), Vector2D(30, 19));
}

TEST(Juego, EnemigoQueLlegaALaNaveTerminaLaPartida) {
    std::vector<std::string> filas(18, std::string(60, ' '));
    filas[17][59] = 'M';
    Juego juego({filas});

    for (int i = 0; i < 45; i++) juego.avanzarCuadro();

    EXPECT_TRUE(juego.haTerminado());
    EXPECT_FALSE(juego.haGanado());
    EXPECT_EQ(juego.getVidas(), 0);
}

TEST(Juego, ProyectilGastaUnaCeldaDeBunker) {
    std::vector<std::string> filas(17, std::string(60, ' '));
    filas[0][5] = 'M';
    filas[16][30] = '#';
    Juego juego({filas});
    juego.aplicarTecla(' ');

    juego.avanzarCuadro();
    juego.avanzarCuadro();

    EXPECT_EQ(juego.resistenciaBunker(30, 16), 2);
    EXPECT_EQ(juego.dibujar()[16][30], '+');
}

TEST(Juego, TieneTresOleadasValidas) {
    Juego juego(crearOleadas());

    EXPECT_EQ(juego.getOleada(), 1);
    EXPECT_EQ(juego.getVidas(), 3);
    EXPECT_GT(juego.enemigosRestantes(), 0);
}

TEST(ColaDeComandos, DosHilosNoPierdenTeclas) {
    ColaDeComandos cola;
    auto agregarMil = [&cola](char tecla) {
        for (int i = 0; i < 1000; i++) {
            cola.agregar(tecla);
        }
    };
    std::thread primero(agregarMil, 'a');
    std::thread segundo(agregarMil, 'd');
    primero.join();
    segundo.join();

    int total = 0;
    int izquierdas = 0;
    std::optional<char> tecla = cola.sacar();
    while (tecla.has_value()) {
        total++;
        if (*tecla == 'a') izquierdas++;
        tecla = cola.sacar();
    }
    EXPECT_EQ(total, 2000);
    EXPECT_EQ(izquierdas, 1000);
}

TEST(Grilla, AsignacionDeMovimientoLiberaElDestinoAnterior) {
    Grilla<char> origen(2, 1);
    origen.at(0, 0) = 'A';
    Grilla<char> destino(3, 3);
    destino = std::move(origen);

    EXPECT_TRUE(origen.vacia());
    EXPECT_EQ(destino.getAncho(), 2);
    EXPECT_EQ(destino.at(0, 0), 'A');
}

TEST(Nodriza, RebotaYSeDibujaHerida) {
    Nodriza nodriza(Vector2D(59, 4));
    nodriza.avanzar(3);
    EXPECT_EQ(nodriza.posicion(), Vector2D(58, 4));
    nodriza.recibirImpacto();
    EXPECT_EQ(nodriza.caracter(), 'n');
    EXPECT_FALSE(nodriza.destruida());
}
