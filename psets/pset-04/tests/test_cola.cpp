#include <gtest/gtest.h>
#include <thread>
#include "../src/cola_de_comandos.h"

TEST(ColaDeComandos, VaciaDevuelveOptionalVacio) {
    ColaDeComandos cola;
    EXPECT_FALSE(cola.sacar().has_value());
    cola.agregar('a');
    std::optional<char> tecla = cola.sacar();
    ASSERT_TRUE(tecla.has_value());
    EXPECT_EQ(*tecla, 'a');
}

TEST(ColaDeComandos, DosHilosAgreganSinPerderTeclas) {
    ColaDeComandos cola;
    const int porHilo = 10000;
    std::thread uno([&cola]() {
        for (int i = 0; i < porHilo; i++) cola.agregar('a');
    });
    std::thread dos([&cola]() {
        for (int i = 0; i < porHilo; i++) cola.agregar('d');
    });
    uno.join();
    dos.join();

    EXPECT_EQ(cola.tamano(), 2 * porHilo);
    int as = 0;
    int ds = 0;
    while (std::optional<char> t = cola.sacar()) {
        if (*t == 'a') as++;
        if (*t == 'd') ds++;
    }
    EXPECT_EQ(as, porHilo);
    EXPECT_EQ(ds, porHilo);
}
