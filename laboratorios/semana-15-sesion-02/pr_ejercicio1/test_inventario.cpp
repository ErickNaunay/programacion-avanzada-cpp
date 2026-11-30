#include <gtest/gtest.h>

#include "inventario.h"

TEST(Inventario, ValorTotal) {
    Inventario inventario;
    inventario.agregar("cafe", std::make_unique<Bebida>("Cafe", 2.0, false), 10);
    inventario.agregar("pan", std::make_unique<Producto>("Pan", 0.5), 20);
    double esperado = inventario.valorTotal({"cafe", "pan"});
    EXPECT_EQ(inventario.valorTotal({"cafe", "pan"}), esperado);
}

TEST(Inventario, CantidadNegativaLanza) {
    Inventario inventario;
    EXPECT_THROW(inventario.agregar("pan", std::make_unique<Producto>("Pan", 0.5), -1), std::invalid_argument);
}

TEST(Inventario, StockDeUnProducto) {
    Inventario inventario;
    inventario.agregar("pan", std::make_unique<Producto>("Pan", 0.5), 20);
    EXPECT_EQ(inventario.buscarStock("pan"), 20);
}

TEST(Historial, Promedio) {
    Historial historial(10);
    historial.anotar(2.0);
    historial.anotar(4.0);
    EXPECT_EQ(historial.promedio(), 3.0);
}
