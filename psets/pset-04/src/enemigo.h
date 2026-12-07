#pragma once

#include <memory>

#include "entidad.h"
#include "proyectil.h"

class Enemigo : public Entidad {
public:
    explicit Enemigo(Vector2D nuevaPosicion)
        : Entidad(nuevaPosicion) {}

    virtual ~Enemigo() = default;

    virtual void mover(int cuadro) = 0;
    virtual bool debeDisparar(int cuadro) const = 0;
    virtual int puntos() const = 0;

    virtual std::unique_ptr<Proyectil> disparar() const {
        Vector2D origen(posicion.getX(), posicion.getY() + 1);
        return std::make_unique<Proyectil>(origen, TipoProyectil::Enemigo);
    }
};
