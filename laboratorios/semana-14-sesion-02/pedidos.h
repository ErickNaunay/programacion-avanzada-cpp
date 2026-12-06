

#pragma once

#include <atomic>
#include <map>
#include <mutex>
#include <optional>
#include <stdexcept>
#include <vector>

// Laboratorio Integrador II: los pedidos de la cafeteria del campus.

struct Pedido {
    int id;
    int producto;
    int cantidad;
};

struct Venta {
    int id;
    int producto;
    int cantidad;
    double total;
};

// Cola segura para varios hilos.
template <typename T>
class ColaSegura {
public:
    ColaSegura() : siguiente(0) {}

    void agregar(T elemento) {
        std::lock_guard<std::mutex> guardia(candado);
        elementos.push_back(elemento);
    }

    std::optional<T> tomar() {
        std::lock_guard<std::mutex> guardia(candado);

        int total = static_cast<int>(elementos.size());

        if (siguiente >= total) {
            return std::nullopt;
        }

        T elemento = elementos[siguiente];
        siguiente++;

        return elemento;
    }

    int pendientes() {
        std::lock_guard<std::mutex> guardia(candado);

        int total = static_cast<int>(elementos.size());
        return total - siguiente;
    }

private:
    std::vector<T> elementos;
    int siguiente;
    std::mutex candado;
};
using ColaDePedidos = ColaSegura<Pedido>;
class Inventario {
public:
    void registrar(int producto, int unidades) {
        std::lock_guard<std::mutex> guardia(candado);
        stock[producto] = unidades;
    }

    bool descontar(int producto, int cantidad) {
        std::lock_guard<std::mutex> guardia(candado);

        if (stock.count(producto) == 0 || cantidad <= 0) {
            throw std::invalid_argument(
                "Producto invalido o cantidad incorrecta"
            );
        }

        if (stock[producto] < cantidad) {
            return false;
        }

        stock[producto] -= cantidad;
        return true;
    }

    int unidades(int producto) {
        std::lock_guard<std::mutex> guardia(candado);

        if (stock.count(producto) == 0) {
            return 0;
        }

        return stock[producto];
    }

private:
    std::map<int, int> stock;
    std::mutex candado;
};

class Estadisticas {
public:
    Estadisticas()
        : despachados(0), sinStock(0), invalidos(0) {}

    void anotarDespachado() {
        despachados++;
    }

    void anotarSinStock() {
        sinStock++;
    }

    void anotarInvalido() {
        invalidos++;
    }

    int getDespachados() {
        return despachados.load();
    }

    int getSinStock() {
        return sinStock.load();
    }

    int getInvalidos() {
        return invalidos.load();
    }

private:
    std::atomic<int> despachados;
    std::atomic<int> sinStock;
    std::atomic<int> invalidos;
};

class RegistroDeVentas {
public:
    void anotar(Venta venta) {
        std::lock_guard<std::mutex> guardia(candado);
        ventas.push_back(venta);
    }

    std::vector<Venta> todas() {
        std::lock_guard<std::mutex> guardia(candado);
        return ventas;
    }

private:
    std::vector<Venta> ventas;
    std::mutex candado;
};

