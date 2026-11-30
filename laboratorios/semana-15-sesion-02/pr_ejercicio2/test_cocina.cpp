#include <gtest/gtest.h>

#include "cocina.h"

TEST(Cola, SacarDevuelveElPrimero) {
    ColaDePedidos cola;
    cola.agregar({1, 2});
    cola.agregar({2, 1});
    EXPECT_EQ(cola.sacar().numero, 1);
}

TEST(Cola, RechazaUnidadesNoPositivas) {
    ColaDePedidos cola;
    EXPECT_THROW(cola.agregar({1, 0}), std::invalid_argument);
}

TEST(Turno, AtiendeTodos) {
    std::vector<Pedido> pedidos;
    for (int i = 0; i < 100; i++) {
        pedidos.push_back({i, 1});
    }
    EXPECT_EQ(atenderTurno(pedidos), 100);
}
