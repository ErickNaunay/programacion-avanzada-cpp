#include <gtest/gtest.h>

#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "nivel.h"

static std::string filaVacia() {
    return std::string(60, ' ');
}

static void esperarMensaje(std::vector<std::string> descripcion, const std::string& mensaje) {
    try {
        Nivel nivel(std::move(descripcion));
        FAIL() << "no lanzo excepcion";
    } catch (const std::invalid_argument& e) {
        EXPECT_EQ(std::string(e.what()), mensaje);
    }
}

TEST(Nivel, CantidadDeFilasInvalida) {
    esperarMensaje({}, "cantidad de filas invalida");
    esperarMensaje(std::vector<std::string>(19, filaVacia()), "cantidad de filas invalida");
}

TEST(Nivel, FilaDeLargoDistinto) {
    esperarMensaje({filaVacia(), std::string(59, ' ')}, "fila de largo distinto a 60");
    esperarMensaje({std::string(61, ' ')}, "fila de largo distinto a 60");
}

TEST(Nivel, CaracterDesconocido) {
    std::string fila = filaVacia();
    fila[10] = 'X';
    esperarMensaje({fila}, "caracter desconocido en el nivel");
}

TEST(Nivel, CreaEnemigosYBunkeres) {
    std::string fila0 = filaVacia();
    fila0[2] = 'W';
    fila0[5] = 'N';
    std::string fila1 = filaVacia();
    fila1[7] = 'M';
    fila1[8] = 'B';
    fila1[20] = '#';
    Nivel nivel({fila0, fila1});

    auto enemigos = nivel.crearEnemigos();
    ASSERT_EQ(enemigos.size(), 4u);
    EXPECT_EQ(enemigos[0]->getPosicion(), Vector2D(2, 0));
    EXPECT_EQ(enemigos[0]->simbolo(), 'W');
    EXPECT_EQ(enemigos[3]->getPosicion(), Vector2D(8, 1));

    Grilla<int> bunkeres = nivel.crearBunkeres();
    EXPECT_EQ(bunkeres.at(20, 1), 3);
    EXPECT_EQ(bunkeres.at(21, 1), 0);
}

TEST(Nivel, SeMueve) {
    std::string fila = filaVacia();
    fila[0] = 'W';
    Nivel origen({fila});
    Nivel destino(std::move(origen));
    EXPECT_EQ(destino.cantidadDeFilas(), 1);
    EXPECT_EQ(destino.crearEnemigos().size(), 1u);
}
