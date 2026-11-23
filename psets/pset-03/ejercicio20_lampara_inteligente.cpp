// Ejercicio 20: Encendible, Regulable y LamparaInteligente (desde cero, dos interfaces)
//
// Este archivo no tiene codigo de partida. Escribe tus propios includes, tus
// propias clases y tu propio main().
#include <iostream>
using namespace std;
//
// Disena dos interfaces (clases con destructor virtual vacio y solo
// funciones virtuales puras, sin atributos) y una clase que implementa las
// dos:
//
// Encendible: void encender(), void apagar(), bool estaEncendido().
class Encendible{
public:
    virtual ~Encendible(){
    }
    virtual void encender() = 0;
    virtual void apagar() = 0;
    virtual bool estaEncendido() = 0;
};
//
// Regulable: int nivel(), void subir(), void bajar().
class Regulable{
public:
    virtual ~Regulable(){
    }
    virtual int nivel() = 0;
    virtual void subir() = 0;
    virtual void bajar() = 0;
};
//
// LamparaInteligente: hereda publicamente de Encendible y de Regulable.
// Atributos privados encendida (bool) y brillo (int), que el constructor
// sin parametros pone en false y 0. Reglas:
// - encender() la enciende y, si el brillo esta en 0, lo pone en 5.
// - apagar() la apaga y pone el brillo en 0.
// - subir() suma 1 al brillo, sin pasar de 10, solo si esta encendida.
// - bajar() resta 1 al brillo, sin bajar de 1, solo si esta encendida.
// - nivel() devuelve el brillo; estaEncendido(), encendida.
class LamparaInteligente : public Encendible, public Regulable{
private:
    bool encendida;
    int brillo;

public:
    LamparaInteligente(){
        encendida = false;
        brillo = 0;
    }

    void encender() override{
        encendida = true;

        if(brillo == 0){
            brillo = 5;
        }
    }

    void apagar() override{
        encendida = false;
        brillo = 0;
    }

    bool estaEncendido() override{
        return encendida;
    }

    int nivel() override{
        return brillo;
    }

    void subir() override{
        if(encendida && brillo < 10){
            brillo++;
        }
    }

    void bajar() override{
        if(encendida && brillo > 1){
            brillo--;
        }
    }
};
//
// Una funcion libre void subirAlMaximo(Regulable* r) que llama subir()
// hasta que nivel() sea 10, y una funcion libre void apagarSiEstaEncendido(
// Encendible* e) que apaga solo si esta encendido.
void subirAlMaximo(Regulable* r){
    while(r->nivel() < 10){
        r->subir();
    }
}

void apagarSiEstaEncendido(Encendible* e){
    if(e->estaEncendido()){
        e->apagar();
    }
}
//
// En main(): crea una LamparaInteligente y dos punteros a ella, uno
// Encendible* y uno Regulable*. Imprime el estado con los textos de la
// salida esperada: encendida al inicio; llama subir() estando apagada e
// imprime el nivel; enciende e imprime el nivel; sube al maximo con la
// funcion libre e imprime el nivel; baja una vez e imprime el nivel; apaga
// con la funcion libre e imprime si esta encendida y el nivel. Usa
// std::boolalpha para los bool.
int main(){
    LamparaInteligente lampara;

    Encendible* e = &lampara;
    Regulable* r = &lampara;

    cout << boolalpha;

    cout << "Encendida al inicio: " << e->estaEncendido() << endl;
    r->subir();

    cout << "Nivel tras subir apagada: " << r->nivel() << endl;
    e->encender();

    cout << "Nivel al encender: " << r->nivel() << endl;
    subirAlMaximo(r);

    cout << "Nivel al maximo: " << r->nivel() << endl;
    r->bajar();

    cout << "Nivel tras bajar: " << r->nivel() << endl;
    apagarSiEstaEncendido(e);

    cout << "Encendida al final: " << e->estaEncendido() << endl;

    cout << "Nivel al final: " << r->nivel() << endl;

    return 0;
}
//
// Compilar: g++ -std=c++20 -Wall -Wextra -g -o ejercicio20 ejercicio20_lampara_inteligente.cpp
// Ejecutar: ./ejercicio20
//
// Salida esperada:
// Encendida al inicio: false
// Nivel tras subir apagada: 0
// Nivel al encender: 5
// Nivel al maximo: 10
// Nivel tras bajar: 9
// Encendida al final: false
// Nivel al final: 0
