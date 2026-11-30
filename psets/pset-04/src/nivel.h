#pragma once

#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

#include "constantes.h"
#include "fabrica_enemigos.h"
#include "grilla.h"

class Nivel {
public:
    Nivel(std::vector<std::string> descripcion) {//Recibe la lista de filas.
        if (descripcion.empty() || static_cast<int>(descripcion.size()) > MAX_FILAS_NIVEL) {
            throw std::invalid_argument("cantidad de filas invalida");//0 o mas de 18 renglones
        }
        for (const std::string& fila : descripcion) {// pasa por cada fila
            //Toma la primera fila y llámala fila. Cuando termines, toma la segunda.
            if (static_cast<int>(fila.size()) != ANCHO_CAMPO) {//cuenta si tienen 60
                throw std::invalid_argument("fila de largo distinto a 60");
            }
            for (char c : fila) { // pasa por cada letra de esa fila
                if (c != ' ' && c != '#' && !esCaracterDeEnemigo(c)) {// lo que hay en la casilla existe
                    throw std::invalid_argument("caracter desconocido en el nivel");
                }
            }
        }
        filas = std::move(descripcion);
    }// osea si la fila no mide 60 da error
// que no se pueda copiar
    Nivel(const Nivel& otro) = delete;
    Nivel& operator=(const Nivel& otro) = delete;
    Nivel(Nivel&& otro) noexcept = default;
    Nivel& operator=(Nivel&& otro) noexcept = default;

    std::vector<std::unique_ptr<Enemigo>> crearEnemigos() const {// busca en la cuadrilla las letras
                                                                // segun eso va poniendo lo que hay 
        std::vector<std::unique_ptr<Enemigo>> enemigos;
        for (int y = 0; y < static_cast<int>(filas.size()); y++) {
            for (int x = 0; x < ANCHO_CAMPO; x++) {
                if (esCaracterDeEnemigo(filas[y][x])) {
                    enemigos.push_back(crearEnemigo(filas[y][x], Vector2D(x, y)));
                }
            }
        }
        return enemigos;
    }

    Grilla<int> crearBunkeres() const { //crea un bunker lo mismo pero si ve # cra un bunker
        Grilla<int> bunkeres(ANCHO_CAMPO, ALTO_CAMPO, 0);
        for (int y = 0; y < static_cast<int>(filas.size()); y++) {
            for (int x = 0; x < ANCHO_CAMPO; x++) {
                if (filas[y][x] == '#') {
                    bunkeres.at(x, y) = 3;
                }
            }
        }
        return bunkeres;
    }

    int cantidadDeFilas() const {
        return filas.size();  // cuántos renglones tiene la hoja
    }

private:
    std::vector<std::string> filas;
};
