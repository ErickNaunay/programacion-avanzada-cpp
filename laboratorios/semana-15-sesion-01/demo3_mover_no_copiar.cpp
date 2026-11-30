// Demostracion 3: una clase que se mueve y no se copia.
//
//     g++ -std=c++20 -Wall -Wextra demo3_mover_no_copiar.cpp -o demo3 && ./demo3

#include <iostream>
#include <string>
#include <utility>
#include <vector>

class Nivel {
public:
    Nivel(std::vector<std::string> filasDelNivel) {
        filas = std::move(filasDelNivel);
    }

    // No se copia: las dos funciones de copia quedan borradas.
    Nivel(const Nivel&) = delete;
    Nivel& operator=(const Nivel&) = delete;

    // Se mueve: el compilador escribe el movimiento, atributo por atributo.
    Nivel(Nivel&&) = default;
    Nivel& operator=(Nivel&&) = default;

    int cantidadDeFilas() const {
        return static_cast<int>(filas.size());
    }

private:
    std::vector<std::string> filas;
};

int main() {
    Nivel primero(std::vector<std::string>(3, std::string(60, ' ')));
    std::cout << "Antes de mover: " << primero.cantidadDeFilas() << " filas\n";

    std::vector<Nivel> oleadas;
    oleadas.push_back(std::move(primero));
    // oleadas.push_back(primero);  // error: use of deleted function 'Nivel::Nivel(const Nivel&)'
    // Nivel copia = oleadas[0];      // el mismo error

    std::cout << "En el vector: " << oleadas[0].cantidadDeFilas() << " filas\n";
    std::cout << "El origen, despues de mover: " << primero.cantidadDeFilas() << " filas\n";
    return 0;
}
