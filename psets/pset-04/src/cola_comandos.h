#pragma once

#include <mutex>
#include <optional>
#include <queue>

class ColaDeComandos {
private:
    std::queue<char> teclas;
    std::mutex candado;
public:
    void agregar(char tecla) {
        std::lock_guard<std::mutex> guardia(candado);
        teclas.push(tecla);
    }

    std::optional<char> sacar() {
        std::lock_guard<std::mutex> guardia(candado);
        if (teclas.empty()) {
            return std::nullopt;
        }
        char tecla = teclas.front();
        teclas.pop();
        return tecla;
    }
};
