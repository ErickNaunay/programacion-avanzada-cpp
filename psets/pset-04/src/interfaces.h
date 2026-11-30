#pragma once

#include "grilla.h"
#include "vector2d.h"

class Dibujable {// interfaz que hace que dice qeu funciones existen 
//virtual hace que las clases hijas tengan su propia version, =0 pura
    public:
    virtual ~Dibujable() = default;
    virtual void dibujar(Grilla<char>& pantalla) const = 0;
};
//tienen destructor virtual porque
//C++ solo llama al destructor de la base. Lo de la hija no se limpia. Es comportamiento indefinido,
class Colisionable {
public:
    virtual ~Colisionable() = default;
    virtual Vector2D getPosicion() const = 0;
    virtual void recibirImpacto() = 0;
};
