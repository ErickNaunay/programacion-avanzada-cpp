#include <gtest/gtest.h>
#include "../src/nivel.h"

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
