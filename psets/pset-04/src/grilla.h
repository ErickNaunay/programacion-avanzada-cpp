#pragma once

#include <algorithm>
#include <stdexcept>

template <typename T>
class Grilla {// Tiene tres números 
    //ancho, alto y un puntero, 
    //y el puntero apunta al bloque de celdas, que está en otro lugar de la memoria
public:
    Grilla(int ancho0, int alto0, T valorInicial = T()) {
        if (ancho0 <= 0 || alto0 <= 0) { //Primero valida. Si las medidas son 0 o negativas,
            // lanza la excepción antes de pedir memoria, así que no queda nada que liberar.
            throw std::invalid_argument("dimensiones de la grilla invalidas");
        }
        ancho = ancho0;
        alto = alto0;
        datos = new T[ancho * alto];//pide al sistema un bloque para todas las celdas. 
                                    //datos es un puntero al inicio de ese bloque.
        std::fill(datos, datos + ancho * alto, valorInicial);//pone valorInicial en todas las celdas. Por ejemplo, 
                                                            //' ' para la pantalla o 0 para los búnkeres.
    }

    ~Grilla() {
        delete[] datos;//cuando la grilla deja de existir,y devuelve la memoria con delete[].
    }

    Grilla(const Grilla& otra) = delete;// no deja copiar 
    Grilla& operator=(const Grilla& otra) = delete;

//Si Grilla se copiara, la copia automática copiaría el puntero datos, 
//así que las dos grillas apuntarían al mismo bloque. 
//Cuando se destruyan, las dos harían delete[] sobre la misma memoria





    Grilla(Grilla&& otra) noexcept {// constructor de movimiento
        ancho = otra.ancho; // 1. copio los números
        alto = otra.alto;
        datos = otra.datos; // 2. me llevo el puntero al bloque
        otra.ancho = 0;
        otra.alto = 0;          // 3. dejo a "otra" vacía
        otra.datos = nullptr; //Cuando a muera, su destructor hará delete[] nullptr, 
                              //y delete[] sobre nullptr no hace nada.
    }

    Grilla& operator=(Grilla&& otra) noexcept { // asignar movimiento
    if (this != &otra) {         // A. ¿no me estoy asignando a mí misma?
        delete[] datos;          // B. devuelvo MI bloque viejo
        ancho = otra.ancho;      // C. me llevo lo de "otra"
        alto = otra.alto;
        datos = otra.datos;
        otra.ancho = 0;          // D. dejo a "otra" vacía
        otra.alto = 0;
        otra.datos = nullptr;
    }
    return *this;                // E. me devuelvo a mí misma
}

    T& at(int x, int y) {   //validar revisa que (x, y) esté dentro. Si no, lanza std::out_of_range
        validar(x, y);
        return datos[y * ancho + x];
    }

    const T& at(int x, int y) const {
        validar(x, y);
        return datos[y * ancho + x];
    }

    bool contiene(int x, int y) const {
        return x >= 0 && x < ancho && y >= 0 && y < alto;
    }

    void rellenar(T valor) {
        std::fill(datos, datos + ancho * alto, valor);
    }

    int getAncho() const {
        return ancho;
    }

    int getAlto() const {
        return alto;
    }

    bool vacia() const {
        return datos == nullptr;
    }

private:
    int ancho;
    int alto;
    T* datos;

    void validar(int x, int y) const {
        if (!contiene(x, y)) {
            throw std::out_of_range("posicion fuera de la grilla");
        }
    }
};
