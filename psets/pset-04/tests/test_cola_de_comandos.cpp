#include <gtest/gtest.h>

#include <thread>

#include "cola_de_comandos.h"

TEST(ColaDeComandos, SacaEnOrdenYVaciaDevuelveNada) {
    ColaDeComandos cola;
    EXPECT_FALSE(cola.sacar().has_value());
    cola.agregar('a');
    cola.agregar(' ');
    cola.agregar('d');
    EXPECT_EQ(cola.sacar().value(), 'a');
    EXPECT_EQ(cola.sacar().value(), ' ');
    EXPECT_EQ(cola.sacar().value(), 'd');
    EXPECT_FALSE(cola.sacar().has_value());
}

TEST(ColaDeComandos, DosHilosAgreganSinPerderTeclas) {
    ColaDeComandos cola;
    const int porHilo = 10000;
    std::thread primero([&cola]() {
        for (int i = 0; i < porHilo; i++) {
            cola.agregar('a');
        }
    });
    std::thread segundo([&cola]() {
        for (int i = 0; i < porHilo; i++) {
            cola.agregar('d');
        }
    });
    primero.join();
    segundo.join();

    EXPECT_EQ(cola.tamanio(), 2 * porHilo);
    int as = 0;
    int ds = 0;
    while (auto tecla = cola.sacar()) {
        if (tecla.value() == 'a') {
            as++;
        } else if (tecla.value() == 'd') {
            ds++;
        }
    }
    EXPECT_EQ(as, porHilo);
    EXPECT_EQ(ds, porHilo);
}
