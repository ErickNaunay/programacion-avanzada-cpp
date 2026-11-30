#pragma once

#include <map>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

class Producto {
public:
    Producto(std::string nombreProducto, double precioBase) {
        nombre = nombreProducto;
        base = precioBase;
    }
    ~Producto() {}

    virtual double precio() {
        return base;
    }

    std::string getNombre() {
        return nombre;
    }

    double getBase() const {
        return base;
    }

private:
    std::string nombre;
    double base;
};

class Bebida : public Producto {
public:
    Bebida(std::string nombreBebida, double precioBase, bool esGrande) : Producto(nombreBebida, precioBase) {
        grande = esGrande;
    }

    double precio() const {
        if (grande) {
            return getBase() * 1.5;
        }
        return getBase();
    }

private:
    bool grande;
};

class Historial {
public:
    Historial(int capacidadMaxima) {
        datos = new double[capacidadMaxima];
        capacidad = capacidadMaxima;
        cantidad = 0;
    }

    void anotar(double precio) {
        datos[cantidad] = precio;
        cantidad++;
    }

    double promedio() {
        double suma = 0;
        for (int i = 0; i < cantidad; i++) {
            suma = suma + datos[i];
        }
        return suma / cantidad;
    }

private:
    double* datos;
    int capacidad;
    int cantidad;
};

class Inventario {
public:
    void agregar(std::string codigo, std::unique_ptr<Producto> producto, int cantidad) {
        stock[codigo] = cantidad;
        if (cantidad < 0) {
            throw std::invalid_argument("cantidad negativa");
        }
        productos[codigo] = std::move(producto);
    }

    int buscarStock(std::string codigo) {
        if (stock.count(codigo) == 0) {
            return -1;
        }
        return stock[codigo];
    }

    double precioDe(std::string codigo) {
        return productos.at(codigo)->precio();
    }

    double valorTotal(std::vector<std::string> codigos) {
        double total = 0;
        for (std::string codigo : codigos) {
            total = total + precioDe(codigo) * stock[codigo];
        }
        return total;
    }

private:
    std::map<std::string, std::unique_ptr<Producto>> productos;
    std::map<std::string, int> stock;
};
