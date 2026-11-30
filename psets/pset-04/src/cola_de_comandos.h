#pragma once

#include <mutex>
#include <optional>
#include <queue>
// dos hilos, uno espera a que hago yo y el otro corre el juego
class ColaDeComandos {
public:
        void agregar(char tecla) {
        std::lock_guard<std::mutex> candado(mutex);   // toma la llave (o espera si está ocupada)
        teclas.push(tecla);                           // osea pone al final de la fila
    }                                                 // al salir de la función: devuelve la llave SOLA

        std::optional<char> sacar() {//basicamente saca
            //sacar devuelve optional Porque la fila puede estar vacía. Así no se inventa una tecla falsa.
        std::lock_guard<std::mutex> candado(mutex);   // toma la llave
        if (teclas.empty()) {
            return std::nullopt;                      // bandeja vacía: caja vacía
        }
        char tecla = teclas.front();                  // mira la primera tecla
        teclas.pop();                                 // la quita de la bandeja
        return tecla;                                 // la entrega
    }                                                 // devuelve la llave

    int tamanio() const {
        std::lock_guard<std::mutex> candado(mutex);
        return teclas.size();
    }

private:
    mutable std::mutex mutex; // el mutex hace que haya solo un acceso 
    //mutable Permite tomar la llave dentro de tamanio(), que es const.
    std::queue<char> teclas;
};
