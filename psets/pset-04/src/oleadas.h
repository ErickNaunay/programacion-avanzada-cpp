#pragma once

#include <vector>
#include <string>

#include "nivel.h"

inline std::vector<std::vector<std::string>>
crearOleadas() {

    // ========================================
    // OLEADA 1: INVASION INICIAL
    // ========================================

    std::vector<std::string> oleada1(
        16, std::string(Nivel::ANCHO, ' '));

    // Enemigos rasos
    for (int x : {12, 19, 26, 33, 40, 47}) {
        oleada1[0][x] = 'W';
    }

    // Enemigos zigzag
    for (int x : {18, 30, 42}) {
        oleada1[2][x] = 'M';
    }

    // Tres bunkeres
    for (int inicio : {8, 25, 42}) {
        for (int y = 14; y <= 15; y++) {
            for (int x = inicio; x < inicio + 7; x++) {
                oleada1[y][x] = '#';
            }
        }
    }


    // ========================================
    // OLEADA 2: CONTRAATAQUE
    // ========================================

    std::vector<std::string> oleada2(
        16, std::string(Nivel::ANCHO, ' '));

    // Nodrizas
    for (int x : {15, 44}) {
        oleada2[0][x] = 'N';
    }

    // Enemigos rasos
    for (int x : {10, 18, 26, 34, 42, 50}) {
        oleada2[2][x] = 'W';
    }

    // Enemigos zigzag
    for (int x : {14, 24, 34, 44}) {
        oleada2[4][x] = 'M';
    }

    // Enemigos centinela
    for (int x : {20, 40}) {
        oleada2[6][x] = 'C';
    }

    // Tres bunkeres
    for (int inicio : {8, 25, 42}) {
        for (int y = 14; y <= 15; y++) {
            for (int x = inicio; x < inicio + 7; x++) {
                oleada2[y][x] = '#';
            }
        }
    }


    // ========================================
    // OLEADA 3: INVASION FINAL
    // ========================================

    std::vector<std::string> oleada3(
        16, std::string(Nivel::ANCHO, ' '));

    // Nodrizas
    for (int x : {10, 30, 49}) {
        oleada3[0][x] = 'N';
    }

    // Enemigos rasos
    for (int x : {8, 16, 24, 32, 40, 48, 56}) {
        oleada3[2][x] = 'W';
    }

    // Enemigos zigzag
    for (int x : {12, 21, 30, 39, 48}) {
        oleada3[4][x] = 'M';
    }

    // Enemigos centinela
    for (int x : {10, 23, 36, 49}) {
        oleada3[6][x] = 'C';
    }

    // Solamente dos bunkeres
    for (int inicio : {12, 40}) {
        for (int y = 14; y <= 15; y++) {
            for (int x = inicio; x < inicio + 7; x++) {
                oleada3[y][x] = '#';
            }
        }
    }


    // Devolver las tres configuraciones
    return {oleada1, oleada2, oleada3};
}