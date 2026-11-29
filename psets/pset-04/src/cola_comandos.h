#pragma once

#include <mutex>
#include <optional>
#include <queue>

class ColaDeComandos {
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

private:
    std::queue<char> comandos;
    std::mutex candado;
};