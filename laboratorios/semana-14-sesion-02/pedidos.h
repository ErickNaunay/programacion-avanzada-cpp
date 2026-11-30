
#pragma once

#include <atomic>
#include <map>
#include <mutex>
#include <optional>
#include <stdexcept>
#include <vector>

struct Pedido {
    int id;
    int producto;
    int cantidad;
};

class ColaDePedidos {
public:
    ColaDePedidos() {
        siguiente = 0;
    }

    
    void agregar(Pedido pedido) {
        std::lock_guard<std::mutex> guardia(candado);
        pedidos.push_back(pedido);
    }

    
    std::optional<Pedido> tomar() {
        std::lock_guard<std::mutex> guardia(candado);

        int total = pedidos.size();

        if (siguiente >= total) {
            return std::nullopt;
        }

        Pedido pedido = pedidos[siguiente];
        siguiente++;

        return pedido;
    }

    
    int pendientes() {
        std::lock_guard<std::mutex> guardia(candado);

        int total = pedidos.size();
        return total - siguiente;
    }

private:
    std::vector<Pedido> pedidos;
    int siguiente;
    std::mutex candado;
};

class Inventario {
public:
    
    void registrar(int producto, int unidades) {
        std::lock_guard<std::mutex> guardia(candado);
        stock[producto] = unidades;
    }

    
    bool descontar(int producto, int cantidad) {
        std::lock_guard<std::mutex> guardia(candado);

        if (stock.count(producto) == 0 || cantidad <= 0) {
            throw std::invalid_argument("Producto invalido o cantidad incorrecta");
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
    Estadisticas() {
        despachados = 0;
        sinStock = 0;
        invalidos = 0;
    }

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
