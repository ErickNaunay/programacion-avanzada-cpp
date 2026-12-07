#pragma once

#include "grilla.h"
using namespace std;

class Dibujable{
public:
    virtual void dibujar(Grilla<char>& pantalla) const = 0;
    
    virtual ~Dibujable() = default;
};