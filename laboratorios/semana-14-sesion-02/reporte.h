
#pragma once

#include <algorithm>
#include <numeric>
#include <optional>
#include <set>
#include <vector>

#include "pedidos.h"

// Laboratorio Integrador II: el reporte de cierre del dia.

// Suma el total de todas las ventas.
inline double totalVendido(std::vector<Venta> ventas) {
    return std::accumulate(
        ventas.begin(),
        ventas.end(),
        0.0,
        [](double total, const Venta& venta) {
            return total + venta.total;
        }
    );
}

// Devuelve la venta de mayor total, o vacio si no hay ventas.
inline std::optional<Venta> ventaMayor(std::vector<Venta> ventas) {
    if (ventas.empty()) {
        return std::nullopt;
    }

    auto mayor = std::max_element(
        ventas.begin(),
        ventas.end(),
        [](const Venta& a, const Venta& b) {
            return a.total < b.total;
        }
    );

    return *mayor;
}

// Cuenta las ventas cuyo total supera el limite.
inline int ventasSobre(std::vector<Venta> ventas, double limite) {
    return static_cast<int>(
        std::count_if(
            ventas.begin(),
            ventas.end(),
            [limite](const Venta& venta) {
                return venta.total > limite;
            }
        )
    );
}

// Cuenta las unidades vendidas de un producto.
inline int unidadesVendidas(std::vector<Venta> ventas, int producto) {
    return std::accumulate(
        ventas.begin(),
        ventas.end(),
        0,
        [producto](int total, const Venta& venta) {
            if (venta.producto == producto) {
                return total + venta.cantidad;
            }

            return total;
        }
    );
}

// Comprueba que ningun id de pedido aparezca en dos ventas.
inline bool idsSinRepetir(std::vector<Venta> ventas) {
    std::set<int> ids;

    std::for_each(
        ventas.begin(),
        ventas.end(),
        [&ids](const Venta& venta) {
            ids.insert(venta.id);
        }
    );

    return ids.size() == ventas.size();
}

