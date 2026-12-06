#include <gtest/gtest.h>

#include <memory>
#include <stdexcept>
#include <thread>
#include <vector>

#include "pedidos.h"
#include "productos.h"
#include "reporte.h"

void agregarMil(ColaSegura<int>* cola) {
    for (int i = 0; i < 1000; i++) {
        cola->agregar(i);
    }
}

void venderMil(Inventario* inventario, int* logradas) {
    for (int i = 0; i < 1000; i++) {
        if (inventario->descontar(1, 1)) {
            (*logradas)++;
        }
    }
}

Venta crearVenta(int id, int producto, int cantidad, double total) {
    Venta venta;
    venta.id = id;
    venta.producto = producto;
    venta.cantidad = cantidad;
    venta.total = total;
    return venta;
}

TEST(ColaSegura, EntregaEnElOrdenEnQueLlegaron) {
    ColaSegura<int> cola;
    cola.agregar(7);
    cola.agregar(9);
    EXPECT_EQ(cola.tomar().value(), 7);
    EXPECT_EQ(cola.tomar().value(), 9);
}

TEST(Inventario, DescuentaCuandoAlcanza) {
    Inventario inventario;
    inventario.registrar(1, 10);
    EXPECT_TRUE(inventario.descontar(1, 4));
    EXPECT_EQ(inventario.unidades(1), 6);
}

// TODO 9: escribe estas pruebas. Las funciones de ayuda de arriba ya estan.
// - Bebida, GrandeCuestaUnaVezYMedia: la misma base de 2.0, chica y grande.
// - Combo, DescuentaDiezPorCientoATravesDeLaBase: un Combo de una bebida
//   grande de 2.0 y un plato de 4.5, guardado en un
//   std::unique_ptr<Producto>, cuesta 6.75 (EXPECT_NEAR).
// - Catalogo, CodigoRepetidoLanzaSinAgregar: el segundo producto con el
//   mismo codigo lanza std::invalid_argument, la cantidad sigue en 1 y el
//   precio es el del primero.
// - Catalogo, PrecioNoPositivoLanza: con precio 0, y el catalogo queda
//   vacio.
// - Catalogo, ProductoDesconocidoNoTienePrecio: precioDe(99) esta vacio.
// - ColaSegura, VaciaDevuelveNullopt: con double; tomar() no tiene valor y
//   pendientes() es 0.
// - Inventario, NoDescuentaSiNoAlcanza: con 3 unidades, descontar 5
//   devuelve false y las unidades siguen en 3.
// - Inventario, ProductoDesconocidoLanza.
// - Inventario, CantidadNoPositivaLanza: con 0 y con -2, y las unidades no
//   cambian.
// - Reporte, TotalMayorYVentasSobre: tres ventas de 13.5, 3.0 y 20.25;
//   el total, el id de la mayor, cuantas pasan de 10 y las unidades
//   vendidas de un producto.
// - Reporte, SinVentasNoHayMayor: con un vector vacio.
// - ColaSegura, DosHilosNoPierdenElementos: dos hilos con agregarMil a la
//   vez; al final quedan 2000 pendientes.
// - Inventario, DosHilosNoVendenDeMas: un producto con 1000 unidades, dos
//   hilos con venderMil a la vez; al final quedan 0 unidades, y entre los
//   dos lograron exactamente 1000.

TEST(Bebida, GrandeCuestaUnaVezYMedia) {
    Bebida chica;
    Bebida grande;

    chica.setDatos(1, 2.0, false);
    grande.setDatos(2, 2.0, true);

    EXPECT_DOUBLE_EQ(chica.precio(), 2.0);
    EXPECT_DOUBLE_EQ(grande.precio(), 3.0);
}

TEST(Combo, DescuentaDiezPorCientoATravesDeLaBase) {
    Bebida bebida;
    bebida.setDatos(1, 2.0, true);

    Plato plato;
    plato.setDatos(2, 4.5);

    std::unique_ptr<Producto> producto =
        std::make_unique<Combo>(3, bebida, plato);

    EXPECT_NEAR(producto->precio(), 6.75, 0.0001);
}

TEST(Catalogo, CodigoRepetidoLanzaSinAgregar) {
    Catalogo catalogo;

    std::unique_ptr<Plato> primero = std::make_unique<Plato>();
    primero->setDatos(1, 4.5);
    catalogo.agregar(std::move(primero));

    std::unique_ptr<Plato> repetido = std::make_unique<Plato>();
    repetido->setDatos(1, 7.0);

    EXPECT_THROW(catalogo.agregar(std::move(repetido)), std::invalid_argument);
    EXPECT_EQ(catalogo.cantidad(), 1);
    EXPECT_DOUBLE_EQ(catalogo.precioDe(1).value(), 4.5);
}

TEST(Catalogo, PrecioNoPositivoLanza) {
    Catalogo catalogo;

    std::unique_ptr<Plato> producto = std::make_unique<Plato>();
    producto->setDatos(1, 0);

    EXPECT_THROW(catalogo.agregar(std::move(producto)), std::invalid_argument);
    EXPECT_EQ(catalogo.cantidad(), 0);
}

TEST(Catalogo, ProductoDesconocidoNoTienePrecio) {
    Catalogo catalogo;

    EXPECT_FALSE(catalogo.precioDe(99).has_value());
}

TEST(ColaSegura, VaciaDevuelveNullopt) {
    ColaSegura<double> cola;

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

    EXPECT_THROW(inventario.descontar(99, 1), std::invalid_argument);
}

TEST(Inventario, CantidadNoPositivaLanza) {
    Inventario inventario;
    inventario.registrar(1, 10);

    EXPECT_THROW(inventario.descontar(1, 0), std::invalid_argument);
    EXPECT_THROW(inventario.descontar(1, -2), std::invalid_argument);
    EXPECT_EQ(inventario.unidades(1), 10);
}

TEST(Reporte, TotalMayorYVentasSobre) {
    std::vector<Venta> ventas;

    ventas.push_back(crearVenta(1, 1, 3, 13.5));
    ventas.push_back(crearVenta(2, 2, 2, 3.0));
    ventas.push_back(crearVenta(3, 1, 4, 20.25));

    EXPECT_DOUBLE_EQ(totalVendido(ventas), 36.75);

    std::optional<Venta> mayor = ventaMayor(ventas);
    ASSERT_TRUE(mayor.has_value());
    EXPECT_EQ(mayor->id, 3);

    EXPECT_EQ(ventasSobre(ventas, 10), 2);
    EXPECT_EQ(unidadesVendidas(ventas, 1), 7);
}

TEST(Reporte, SinVentasNoHayMayor) {
    std::vector<Venta> ventas;

    EXPECT_FALSE(ventaMayor(ventas).has_value());
}

TEST(ColaSegura, DosHilosNoPierdenElementos) {
    ColaSegura<int> cola;

    std::thread hilo1(agregarMil, &cola);
    std::thread hilo2(agregarMil, &cola);

    hilo1.join();
    hilo2.join();

    EXPECT_EQ(cola.pendientes(), 2000);
}

TEST(Inventario, DosHilosNoVendenDeMas) {
    Inventario inventario;
    inventario.registrar(1, 1000);

    int logradas1 = 0;
    int logradas2 = 0;

    std::thread hilo1(venderMil, &inventario, &logradas1);
    std::thread hilo2(venderMil, &inventario, &logradas2);

    hilo1.join();
    hilo2.join();

    EXPECT_EQ(inventario.unidades(1), 0);
    EXPECT_EQ(logradas1 + logradas2, 1000);
}