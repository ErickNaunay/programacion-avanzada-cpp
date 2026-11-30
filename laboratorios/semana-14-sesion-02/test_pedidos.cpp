#include <gtest/gtest.h>

#include <stdexcept>
#include <thread>

#include "pedidos.h"

TEST(ColaDePedidos, EntregaEnElOrdenEnQueLlegaron) {
    ColaDePedidos cola;

    Pedido primero;
    primero.id = 1;
    primero.producto = 2;
    primero.cantidad = 1;

    Pedido segundo;
    segundo.id = 2;
    segundo.producto = 3;
    segundo.cantidad = 2;

    cola.agregar(primero);
    cola.agregar(segundo);

    EXPECT_EQ(cola.tomar()->id, 1);
    EXPECT_EQ(cola.tomar()->id, 2);
}

TEST(Inventario, DescuentaCuandoAlcanza) {
    Inventario inventario;
    inventario.registrar(1, 10);

    EXPECT_TRUE(inventario.descontar(1, 4));
    EXPECT_EQ(inventario.unidades(1), 6);
}

// TODO 5: nuevas pruebas.

TEST(ColaDePedidos, VaciaDevuelveNullopt) {
    ColaDePedidos cola;

    EXPECT_FALSE(cola.tomar().has_value());
    EXPECT_EQ(cola.pendientes(), 0);
}

TEST(Inventario, NoDescuentaSiNoAlcanza) {
    Inventario inventario;
    inventario.registrar(1, 3);

    EXPECT_FALSE(inventario.descontar(1, 5));
    EXPECT_EQ(inventario.unidades(1), 3);
}

TEST(Inventario, ProductoDesconocidoLanza) {
    Inventario inventario;

    EXPECT_THROW(
        inventario.descontar(99, 1),
        std::invalid_argument
    );
}

TEST(Inventario, CantidadNoPositivaLanza) {
    Inventario inventario;
    inventario.registrar(1, 10);

    EXPECT_THROW(
        inventario.descontar(1, 0),
        std::invalid_argument
    );

    EXPECT_THROW(
        inventario.descontar(1, -2),
        std::invalid_argument
    );
}

TEST(Inventario, DosHilosNoVendenDeMas) {
    Inventario inventario;
    inventario.registrar(1, 1000);

    int exitosos = 0;
    std::mutex candado;

    auto vender = [&]() {
        for (int i = 0; i < 1000; i++) {
            if (inventario.descontar(1, 1)) {
                std::lock_guard<std::mutex> guardia(candado);
                exitosos++;
            }
        }
    };

    std::thread hilo1(vender);
    std::thread hilo2(vender);

    hilo1.join();
    hilo2.join();

    EXPECT_EQ(inventario.unidades(1), 0);
    EXPECT_EQ(exitosos, 1000);
}

