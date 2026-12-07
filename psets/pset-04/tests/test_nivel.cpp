#include <gtest/gtest.h>
#include "../src/nivel.h"

#include <type_traits>

std::string filaVacia() {
    return std::string(60, ' ');
}

TEST(Nivel, SinFilasLanza) {
    std::vector<std::string> filas;
    EXPECT_THROW(Nivel{filas}, std::invalid_argument);
}

TEST(Nivel, MasDeDieciochoFilasLanza) {
    std::vector<std::string> filas(19, filaVacia());
    EXPECT_THROW(Nivel{filas}, std::invalid_argument);
}

TEST(Nivel, FilaDeLargoDistintoLanza) {
    std::vector<std::string> filas;
    filas.push_back(std::string(59, ' '));
    EXPECT_THROW(Nivel{filas}, std::invalid_argument);
}

TEST(Nivel, CaracterDesconocidoLanza) {
    std::string fila = filaVacia();
    fila[10] = 'Z';
    std::vector<std::string> filas;
    filas.push_back(fila);
    EXPECT_THROW(Nivel{filas}, std::invalid_argument);
}

TEST(Nivel, NivelValidoSeConstruye) {
    std::string fila = filaVacia();
    fila[5] = 'W';
    fila[10] = '#';
    std::vector<std::string> filas;
    filas.push_back(fila);
    Nivel nivel(std::move(filas));
    EXPECT_EQ(nivel.getAltura(), 1);
    EXPECT_EQ(nivel.caracterEn(0, 5), 'W');
    EXPECT_EQ(nivel.caracterEn(0, 10), '#');
}

TEST(Nivel, SeMueve) {
    std::vector<std::string> filas(2, filaVacia());
    filas[1][3] = 'N';
    Nivel origen(std::move(filas));
    Nivel destino(std::move(origen));
    EXPECT_EQ(destino.getAltura(), 2);
    EXPECT_EQ(destino.caracterEn(1, 3), 'N');
    EXPECT_FALSE(std::is_copy_constructible_v<Nivel>);
}
