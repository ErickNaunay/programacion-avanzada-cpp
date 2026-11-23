// Ejercicio 26: puntajes del concurso (desde cero, algoritmos y lambdas)
//
// Este archivo no tiene codigo de partida. Escribe tus propios includes, tus
// propias funciones y tu propio main().
#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
using namespace std;
//
// Escribe seis funciones libres que reciben un std::vector<int> de
// puntajes (por valor). Ninguna usa un ciclo escrito a mano: cada una usa
// el algoritmo de <algorithm> o <numeric> indicado.
//
// - int posicionDelPrimerPerfecto(std::vector<int> puntajes): la posicion
//   del primer 100 (std::find), o -1 si no hay.
// - int aprobados(std::vector<int> puntajes, int minimo): cuantos son
//   mayores o iguales a minimo (std::count_if con una lambda que captura
//   minimo por valor).
// - int mejor(std::vector<int> puntajes): el mayor (std::max_element), o 0
//   si el vector esta vacio.
// - double promedio(std::vector<int> puntajes): con std::accumulate,
//   empezando en 0.0; 0 si el vector esta vacio.
// - int primeroBajo(std::vector<int> puntajes, int limite): el primer
//   puntaje menor que limite (std::find_if con una lambda), o -1.
// - std::vector<int> podio(std::vector<int> puntajes): ordena la copia de
//   mayor a menor (std::sort con una lambda comparadora) y devuelve un
//   vector con los tres primeros (o con todos, si hay menos de tres).
int posicionDelPrimerPerfecto(vector<int> puntajes){
    auto it = find(puntajes.begin(), puntajes.end(), 100);

    if(it == puntajes.end()){
        return -1;
    }

    return static_cast<int> (it - puntajes.begin());
}

int aprobados(vector<int> puntajes, int minimo){
    return count_if(
        puntajes.begin(),
        puntajes.end(),
        [minimo](int nota){
            return nota >= minimo;
        }
    );
}

int mejor(vector<int> puntajes){
    if(puntajes.empty()){
        return 0;
    }

    return *max_element(puntajes.begin(), puntajes.end());
}

double promedio(std::vector<int> puntajes){
    if(puntajes.empty()){
        return 0;
    }

    double suma = std::accumulate(
        puntajes.begin(),
        puntajes.end(),
        0.0
    );

    return suma / puntajes.size();
}

int primeroBajo(vector<int> puntajes, int limite){
    auto it = find_if(
        puntajes.begin(),
        puntajes.end(),
        [limite](int nota){
            return nota < limite;
        }
    );

    if(it == puntajes.end()){
        return -1;
    }

    return *it;
}

vector<int> podio(vector<int> puntajes){
    sort(
        puntajes.begin(),
        puntajes.end(),
        [](int a, int b){
            return a > b;
        }
    );

    if(puntajes.size() > 3){
        puntajes.resize(3);
    }

    return puntajes;
}
//
// En main(): usa el vector {72, 100, 45, 88, 100, 59, 91, 64} e imprime
// cada resultado con los textos de la salida esperada (minimo 70 para
// aprobados, limite 60 para primeroBajo). Al final, llama mejor y promedio
// con un vector vacio.
int main(){
    vector<int> puntajes = {72, 100, 45, 88, 100, 59, 91, 64};

    cout << "Primer perfecto en la posicion: " << posicionDelPrimerPerfecto(puntajes) << endl;
    cout << "Aprobados con 70: " << aprobados(puntajes, 70) << endl;
    cout << "Mejor: " << mejor(puntajes) << endl;
    cout << "Promedio: " << promedio(puntajes) << endl;
    cout << "Primero bajo 60: " << primeroBajo(puntajes, 60) << endl;

    vector<int> mejores = podio(puntajes);

    cout << "Podio:";
    for(int nota : mejores){
        cout << " " << nota;
    }
    cout << endl;

    vector<int> vacio;

    cout << "Vacio, mejor: " << mejor(vacio) << endl;
    cout << "Vacio, promedio: " << promedio(vacio) << endl;

    return 0;
}
//
// Compilar: g++ -std=c++20 -Wall -Wextra -g -o ejercicio26 ejercicio26_puntajes_algoritmos.cpp
// Ejecutar: ./ejercicio26
//
// Salida esperada:
// Primer perfecto en la posicion: 1
// Aprobados con 70: 5
// Mejor: 100
// Promedio: 77.375
// Primero bajo 60: 45
// Podio: 100 100 91
// Vacio, mejor: 0
// Vacio, promedio: 0
