// Demostracion 2: quitar lo destruido sin saltarse a nadie.
//
//     g++ -std=c++20 -Wall -Wextra demo2_erase_if.cpp -o demo2 && ./demo2

#include <algorithm>
#include <iostream>
#include <memory>
#include <vector>

class Enemigo {
public:
    Enemigo(int columnaInicial, int vidasIniciales) {
        columna = columnaInicial;
        vidas = vidasIniciales;
    }
    virtual ~Enemigo() {}

    bool destruido() const {
        return vidas <= 0;
    }

    int getColumna() const {
        return columna;
    }

private:
    int columna;
    int vidas;
};

std::vector<std::unique_ptr<Enemigo>> crearOleada() {
    // Los enemigos de las columnas 20 y 21 quedaron sin vidas: estan uno al
    // lado del otro en el vector.
    std::vector<std::unique_ptr<Enemigo>> enemigos;
    enemigos.push_back(std::make_unique<Enemigo>(10, 1));
    enemigos.push_back(std::make_unique<Enemigo>(20, 0));
    enemigos.push_back(std::make_unique<Enemigo>(21, 0));
    enemigos.push_back(std::make_unique<Enemigo>(30, 1));
    return enemigos;
}

void imprimir(const std::vector<std::unique_ptr<Enemigo>>& enemigos) {
    std::cout << "  quedan " << enemigos.size() << ":";
    for (const std::unique_ptr<Enemigo>& enemigo : enemigos) {
        std::cout << " columna " << enemigo->getColumna() << (enemigo->destruido() ? " (destruido)" : "");
    }
    std::cout << "\n";
}

int main() {
    std::cout << "Con un indice y erase:\n";
    std::vector<std::unique_ptr<Enemigo>> enemigos = crearOleada();
    for (size_t i = 0; i < enemigos.size(); i++) {
        if (enemigos[i]->destruido()) {
            enemigos.erase(enemigos.begin() + i);
        }
    }
    imprimir(enemigos);

    std::cout << "Con std::erase_if:\n";
    enemigos = crearOleada();
    size_t quitados = std::erase_if(enemigos, [](const std::unique_ptr<Enemigo>& enemigo) {
        return enemigo->destruido();
    });
    std::cout << "  quitados: " << quitados << "\n";
    imprimir(enemigos);
    return 0;
}
