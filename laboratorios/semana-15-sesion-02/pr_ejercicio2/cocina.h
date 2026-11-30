#pragma once

#include <atomic>
#include <mutex>
#include <stdexcept>
#include <thread>
#include <vector>

struct Pedido {
    int numero;
    int unidades;
};

class ColaDePedidos {
public:
    void agregar(Pedido pedido) {
        if (pedido.unidades <= 0) {
            throw std::invalid_argument("unidades no positivas");
        }
        std::lock_guard<std::mutex> guardia(candado);
        pedidos.push_back(pedido);
    }

    bool vacia() {
        return siguiente >= pedidos.size();
    }

    Pedido sacar() {
        Pedido pedido = pedidos[siguiente];
        siguiente++;
        return pedido;
    }

private:
    std::vector<Pedido> pedidos;
    size_t siguiente = 0;
    std::mutex candado;
};

class Estadisticas {
public:
    Estadisticas() {
        atendidos = 0;
        unidades = 0;
    }

    std::atomic<int> atendidos;
    int unidades;
};

struct Turno {
    ColaDePedidos cola;
    Estadisticas estadisticas;
    bool cerrado = false;
};

void cocinar(Turno* turno) {
    while (!turno->cerrado || !turno->cola.vacia()) {
        if (!turno->cola.vacia()) {
            Pedido pedido = turno->cola.sacar();
            turno->estadisticas.atendidos++;
            turno->estadisticas.unidades += pedido.unidades;
        }
    }
}

int atenderTurno(std::vector<Pedido> pedidos) {
    Turno turno;
    std::thread cocinero1(cocinar, &turno);
    std::thread cocinero2(cocinar, &turno);
    for (Pedido pedido : pedidos) {
        turno.cola.agregar(pedido);
    }
    turno.cerrado = true;
    cocinero1.join();
    cocinero2.join();
    return turno.estadisticas.atendidos;
}
