#pragma once

#include <mutex>
#include <optional>
#include <queue>

// Las teclas que deja el hilo del teclado y saca el hilo del juego. El
// candado protege la std::queue: sin el, dos hilos podrian modificarla a la
// vez y perder teclas o romper su estructura interna.
class ColaDeComandos {
public:
    void agregar(char tecla) {
        std::lock_guard<std::mutex> candado(mutex);
        teclas.push(tecla);
    }

    // Vacio si no hay teclas.
    std::optional<char> sacar() {
        std::lock_guard<std::mutex> candado(mutex);
        if (teclas.empty()) {
            return std::nullopt;
        }
        char tecla = teclas.front();
        teclas.pop();
        return tecla;
    }

    int tamano() const {
        std::lock_guard<std::mutex> candado(mutex);
        return static_cast<int>(teclas.size());
    }

private:
    mutable std::mutex mutex;  // mutable para poder bloquearlo en tamano() const
    std::queue<char> teclas;
};
