// Demostracion 1: copiar o mirar. Pasar por valor, por referencia y por
// referencia constante.
//
//     g++ -std=c++20 -Wall -Wextra demo1_const_referencia.cpp -o demo1 && ./demo1

#include <iostream>
#include <string>
#include <vector>

// Por valor: la funcion recibe una copia de las 18 filas.
int contarEnemigosCopia(std::vector<std::string> nivel) {
    std::cout << "  dentro, por valor:      " << &nivel << "\n";
    int total = 0;
    for (std::string fila : nivel) {
        for (char celda : fila) {
            if (celda == 'W' || celda == 'M' || celda == 'N') {
                total++;
            }
        }
    }
    return total;
}

// Por referencia constante: la funcion mira el mismo vector, sin copiarlo,
// y el compilador no la deja modificarlo.
int contarEnemigos(const std::vector<std::string>& nivel) {
    std::cout << "  dentro, por referencia: " << &nivel << "\n";
    int total = 0;
    for (const std::string& fila : nivel) {
        for (char celda : fila) {
            if (celda == 'W' || celda == 'M' || celda == 'N') {
                total++;
            }
        }
    }
    // nivel[0][0] = 'X';  // error: no se puede asignar a una referencia constante
    return total;
}

class Marcador {
public:
    void sumar(int puntos) {
        if (puntos >= 0) {
            total += puntos;
        }
    }

    // const despues de los parentesis: este metodo no cambia el objeto, asi
    // que se puede llamar sobre un Marcador constante.
    int puntos() const {
        return total;
    }

private:
    int total = 0;
};

// Recibe el marcador sin copiarlo y sin poder cambiarlo: solo puede llamar
// a sus metodos const.
void imprimir(const Marcador& marcador) {
    std::cout << "Puntos: " << marcador.puntos() << "\n";
    // marcador.sumar(10);  // error: sumar no es const
}

int main() {
    std::vector<std::string> nivel(18, std::string(60, ' '));
    nivel[0] = std::string(20, ' ') + "WWWWWWWWWWWWWWWWWWWW" + std::string(20, ' ');
    nivel[2] = std::string(28, ' ') + "MMNN" + std::string(28, ' ');

    // &nivel es la direccion del vector: si dentro de la funcion es otra, la
    // funcion recibio una copia.
    std::cout << "  fuera:                  " << &nivel << "\n";
    int porValor = contarEnemigosCopia(nivel);
    int porReferencia = contarEnemigos(nivel);
    std::cout << "Enemigos: " << porValor << " y " << porReferencia << "\n";

    Marcador marcador;
    marcador.sumar(10);
    marcador.sumar(100);
    imprimir(marcador);
    return 0;
}
