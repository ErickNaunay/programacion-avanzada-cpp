
#pragma once

#include <map>
#include <memory>
#include <optional>
#include <stdexcept>
#include <utility>

// Laboratorio Integrador II: el catalogo de la cafeteria del campus.

class Producto {
public:
    virtual ~Producto() {}

    void setCodigo(int nuevoCodigo) {
        codigo = nuevoCodigo;
    }

    int getCodigo() {
        return codigo;
    }

    virtual double precio() = 0;

private:
    int codigo;
};

class Bebida : public Producto {
public:
    Bebida() {
        setCodigo(0);
        precioBase = 0;
        grande = false;
    }

    void setDatos(int codigo, double base, bool esGrande) {
        setCodigo(codigo);
        precioBase = base;
        grande = esGrande;
    }

    double precio() override {
        if (grande) {
            return precioBase * 1.5;
        }

        return precioBase;
    }

private:
    double precioBase;
    bool grande;
};

class Plato : public Producto {
public:
    Plato() {
        setCodigo(0);
        precioFijo = 0;
    }

    void setDatos(int codigo, double nuevoPrecio) {
        setCodigo(codigo);
        precioFijo = nuevoPrecio;
    }

    double precio() override {
        return precioFijo;
    }

private:
    double precioFijo;
};

class Combo : public Producto {
public:
    Combo(int codigo, Bebida nuevaBebida, Plato nuevoPlato)
        : bebida(nuevaBebida), plato(nuevoPlato) {
        setCodigo(codigo);
    }

    double precio() override {
        return (bebida.precio() + plato.precio()) * 0.9;
    }

private:
    Bebida bebida;
    Plato plato;
};

class Catalogo {
public:
    void agregar(std::unique_ptr<Producto> producto) {
        if (!producto) {
            throw std::invalid_argument("producto nulo");
        }

        if (producto->precio() <= 0) {
            throw std::invalid_argument("precio no positivo");
        }

        int codigo = producto->getCodigo();

        if (productos.find(codigo) != productos.end()) {
            throw std::invalid_argument("codigo repetido");
        }

        productos[codigo] = std::move(producto);
    }

    std::optional<double> precioDe(int codigo) {
        auto encontrado = productos.find(codigo);

        if (encontrado == productos.end()) {
            return std::nullopt;
        }

        return encontrado->second->precio();
    }

    int cantidad() {
        return static_cast<int>(productos.size());
    }

private:
    std::map<int, std::unique_ptr<Producto>> productos;
};

