#pragma once

#include <queue>
#include <mutex>
#include <optional>
#include <cstddef>

class ColaDeComandos {
private:
    std::queue<char> comandos;
    mutable std::mutex mutex;

public:
    void agregar(char tecla) {
        std::lock_guard<std::mutex> candado(mutex);

        comandos.push(tecla);
    }

    std::optional<char> sacar() {
        std::lock_guard<std::mutex> candado(mutex);

        if (comandos.empty()) {
            return std::nullopt;
        }

        char tecla = comandos.front();

        comandos.pop();

        return tecla;
    }

    bool vacia() const {
        std::lock_guard<std::mutex> candado(mutex);

        return comandos.empty();
    }

    std::size_t cantidad() const {
        std::lock_guard<std::mutex> candado(mutex);

        return comandos.size();
    }
};