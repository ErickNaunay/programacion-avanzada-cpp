#pragma once

#include <deque>
#include <mutex>
#include <optional>

class ColaDeComandos {
public:
    void agregar(char tecla) {
        std::lock_guard<std::mutex> guardia(candado);
        comandos.push_back(tecla);
    }

    std::optional<char> sacar() {
        std::lock_guard<std::mutex> guardia(candado);
        if (comandos.empty()) {
            return std::nullopt;
        }
        char tecla = comandos.front();
        comandos.pop_front();
        return tecla;
    }

    int pendientes() {
        std::lock_guard<std::mutex> guardia(candado);
        return static_cast<int>(comandos.size());
    }

private:
    std::deque<char> comandos;
    std::mutex candado;
};
