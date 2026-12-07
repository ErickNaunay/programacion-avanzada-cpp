#pragma once

#include "enemigo.h"
#include "grilla.h"

#include <vector>
#include <string>
#include <memory>
#include <stdexcept>
#include <utility>

class Nivel {
private:
    vector<unique_ptr<Enemigo>> enemigos;
    Grilla<int> bunkeres;

public:
    static constexpr int ANCHO = 60;
    static constexpr int ALTO = 20;

    // Constructor
    Nivel(const vector<string>& descripcion)
        : bunkeres(ANCHO, ALTO){

        if (descripcion.empty() ||
            descripcion.size() > 18) {

            throw invalid_argument(
                "cantidad de filas invalida");
        }

        for(size_t y = 0; y < descripcion.size(); y++){

            const string& fila = descripcion[y];

            if(fila.size() != ANCHO){
                throw invalid_argument("fila de largo distinto a 60");
            }

            for(int x = 0; x < ANCHO; x++){

                Vector2D posicion(
                    x, static_cast<int>(y));

                switch(fila[x]){

                    case ' ':
                        break;

                    case '#':
                        bunkeres.at(
                            x, static_cast<int>(y)) = 3;
                        break;

                    case 'W':
                        enemigos.push_back(
                            make_unique<EnemigoRaso>(
                                posicion));
                        break;

                    case 'M':
                        enemigos.push_back(
                            make_unique<EnemigoZigzag>(
                                posicion));
                        break;

                    case 'N':
                        enemigos.push_back(
                            make_unique<Nodriza>(
                                posicion));
                        break;

                    default:
                        throw invalid_argument("caracter desconocido en el nivel");
                }
            }
        }
    }

    Nivel(const Nivel&) = delete;
    Nivel& operator=(const Nivel&) = delete;

    Nivel(Nivel&&) noexcept = default;
    Nivel& operator=(Nivel&&) noexcept = default;

    const vector<unique_ptr<Enemigo>>&
    getEnemigos() const {
        return enemigos;
    }

    const Grilla<int>& getBunkeres() const {
        return bunkeres;
    }

    std::vector<std::unique_ptr<Enemigo>>
    extraerEnemigos() {
        return std::move(enemigos);
    }

    Grilla<int> extraerBunkeres() {
        return std::move(bunkeres);
    }
};