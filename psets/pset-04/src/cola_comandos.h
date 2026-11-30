#pragma once

#include <deque>
#include <mutex>
#include <optional>

class ColaDeComandos {
private:
    std::deque<char> cola_;
    mutable std::mutex candado_;

public:
    void agregar(char tecla) {
        std::lock_guard<std::mutex> guardia(candado_);
        cola_.push_back(tecla);
    }

    std::optional<char> sacar() {
        std::lock_guard<std::mutex> guardia(candado_);
        if (cola_.empty()) {
            return std::nullopt;
        }
        char tecla = cola_.front();
        cola_.pop_front();
        return tecla;
    }

    bool vacia() const {
        std::lock_guard<std::mutex> guardia(candado_);
        return cola_.empty();
    }
};