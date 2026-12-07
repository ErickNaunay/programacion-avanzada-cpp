#pragma once

#include <stdexcept>
#include <utility>
#include <cstddef>
using namespace std;

template <typename T>
class Grilla{
private:
    int ancho;
    int alto;
    T* datos;

public:
    Grilla(int ancho, int alto) : ancho(ancho), alto(alto), datos(nullptr){

        if(ancho <= 0 || alto <= 0){
            throw invalid_argument("dimensiones no positivaas");
        }

        datos = new T[static_cast<size_t>(ancho) * alto]{};
    }

    ~Grilla(){
        delete[] datos;
    }

    Grilla(const Grilla&) = delete;
    Grilla& operator=(const Grilla&) = delete;

    Grilla(Grilla&& otra) noexcept
        : ancho(otra.ancho),
          alto(otra.alto),
          datos(otra.datos){

        otra.ancho = 0;
        otra.alto = 0;
        otra.datos = nullptr;
    }

    Grilla& operator=(Grilla&& otra) noexcept{
        if(this != &otra){
            delete[] datos;

            ancho = otra.ancho;
            alto = otra.alto;
            datos = otra.datos;

            otra.ancho = 0;
            otra.alto = 0;
            otra.datos = nullptr;
        }
        return *this;
    }

    int getAncho() const{
        return ancho;
    }

    int getAlto() const{
        return alto;
    }

    T& at(int x, int y){
        if(x < 0 || x >= ancho || y < 0 || y >= alto){
            throw out_of_range("posicion fuera de la grilla");
        }

        return datos[static_cast<size_t>(y) * ancho + x];
    }

    const T& at(int x, int y) const{
        if(x < 0 || x >= ancho || y < 0 || y >= alto){
            throw out_of_range("posicion fuera de la grilla");
        }

        return datos[static_cast<size_t>(y) * ancho + x];
    }
};