// Ejercicio 27: Ascensor (desde cero, lanzar y atrapar excepciones)
//
// Este archivo no tiene codigo de partida. Escribe tus propios includes
// (necesitas <stdexcept>), tu propia clase y tu propio main().
#include <iostream>
#include <stdexcept>
using namespace std;
//
// Disena la clase Ascensor, con atributos privados pisoActual (int, empieza
// en 0) y cargaKg (double, empieza en 0). El edificio tiene pisos del 0 al
// 10 y el ascensor soporta 450 kg. Metodos:
// - void subirPersona(double kg): si kg <= 0, lanza
//   std::invalid_argument("peso no positivo"); si la carga pasaria de 450,
//   lanza std::runtime_error("sobrecarga") sin cambiar la carga. Si no,
//   suma kg a la carga.
// - void bajarPersona(double kg): si kg <= 0, lanza
//   std::invalid_argument("peso no positivo"); si kg es mayor que la carga,
//   lanza std::runtime_error("no hay tanto peso a bordo"). Si no, resta.
// - void irA(int piso): si el piso no esta entre 0 y 10, lanza
//   std::out_of_range("piso inexistente"); si no, cambia pisoActual.
// - int getPiso() y double getCarga().
class Ascensor{
private:
    int pisoActual;
    double cargaKg;

public:
    Ascensor(){
        pisoActual = 0;
        cargaKg = 0;
    }

    void subirPersona(double kg){
        if(kg <= 0){
            throw invalid_argument("peso no positivo");
        }

        if(cargaKg + kg > 450){
            throw runtime_error("sobrecarga");
        }

        cargaKg += kg;
    }

    void bajarPersona(double kg){
        if(kg <= 0){
            throw invalid_argument("peso no positivo");
        }

        if(kg > cargaKg){
            throw runtime_error("no hay tanto peso a bordo");
        }

        cargaKg -= kg;
    }

    void irA(int piso){
        if(piso < 0 || piso > 10){
            throw out_of_range("piso inexistente");
        }

        pisoActual = piso;
    }

    int getPiso(){
        return pisoActual;
    }

    double getCarga(){
        return cargaKg;
    }
};
//
// En main(), cada operacion que puede fallar va dentro de un try, y cada
// catch atrapa por referencia constante e imprime e.what() con los textos
// de la salida esperada:
// 1. Sube a 80, 95 y 120 kg; imprime la carga.
// 2. En un try: sube 200 kg (falla) y despues va al piso 7 (no debe
//    alcanzar a ejecutarse). Un catch para std::runtime_error. Despues del
//    try, imprime el piso actual.
// 3. En un try: va al piso 12. Un catch para std::out_of_range.
// 4. En un try: baja una persona de -60 kg. Atrapa con std::exception.
// 5. Va al piso 4 sin try (no falla) e imprime piso y carga.
int main(){
    Ascensor ascensor;

    try{
        ascensor.subirPersona(80);
        ascensor.subirPersona(95);
        ascensor.subirPersona(120);

        cout << "Carga: " << ascensor.getCarga() << endl;
    }
    catch(const exception& e){
        cout << "Error: " << e.what() << endl;
    }

    try{
        ascensor.subirPersona(200);
        ascensor.irA(7);
    }
    catch(const runtime_error& e){
        cout << "No se pudo: " << e.what() << endl;
    }

    cout << "Piso actual: " << ascensor.getPiso() << endl;

    try{
        ascensor.irA(12);
    }
    catch(const out_of_range& e){
        cout << "Fuera de rango: " << e.what() << endl;
    }

    try{
        ascensor.bajarPersona(-60);
    }
    catch(const exception& e){
        cout << "Error: " << e.what() << endl;
    }

    ascensor.irA(4);

    cout << "Piso " << ascensor.getPiso() << ", carga " << ascensor.getCarga() << endl;

    return 0;
}
//
// Compilar: g++ -std=c++20 -Wall -Wextra -g -o ejercicio27 ejercicio27_ascensor_excepciones.cpp
// Ejecutar: ./ejercicio27
//
// Salida esperada:
// Carga: 295
// No se pudo: sobrecarga
// Piso actual: 0
// Fuera de rango: piso inexistente
// Error: peso no positivo
// Piso 4, carga 295
