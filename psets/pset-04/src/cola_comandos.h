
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
        std::lock_guard<std::mutex> guardia(candado);
        comandos.push(tecla);
    }

    std::optional<char> sacar() {
        std::lock_guard<std::mutex> guardia(candado);

        if (comandos.empty()) {
            return std::nullopt;
        }

        char tecla = comandos.front();
        comandos.pop();

        return tecla;
    }

    bool estaVacia() const {
        std::lock_guard<std::mutex> guardia(candado);
        return comandos.empty();
    }

    int cantidad() const {
        std::lock_guard<std::mutex> guardia(candado);
        return static_cast<int>(comandos.size());
    }
};
