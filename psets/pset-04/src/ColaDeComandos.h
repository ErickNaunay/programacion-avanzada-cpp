// Cola compartida entre hilos: mutex evita que se mezclen las teclas.
#pragma once

#include <mutex>
#include <optional>
#include <queue>

class ColaDeComandos {
private:
    std::queue<char> comandos;
    mutable std::mutex candado;

public:
    void agregar(char tecla) {
        std::lock_guard<std::mutex> bloqueo(candado);
        comandos.push(tecla);
    }

    std::optional<char> sacar() {
        std::lock_guard<std::mutex> bloqueo(candado);
        if (comandos.empty()) return std::nullopt;
        char tecla = comandos.front();
        comandos.pop();
        return tecla;
    }

    bool estaVacia() const {
        std::lock_guard<std::mutex> bloqueo(candado);
        return comandos.empty();
    }
};
