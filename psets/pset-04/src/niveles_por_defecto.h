#pragma once

#include <string>
#include <utility>
#include <vector>

#include "nivel.h"

inline std::string filaVacia() {
    return std::string(60, ' ');
}

inline std::vector<Nivel> crearNivelesPorDefecto() {
    std::vector<Nivel> niveles;

    std::vector<std::string> n1(8, filaVacia());
    n1[1][10] = 'W';
    n1[1][20] = 'W';
    n1[1][30] = 'M';
    n1[6][12] = '#';
    n1[6][13] = '#';
    n1[6][30] = '#';
    n1[6][31] = '#';
    niveles.emplace_back(std::move(n1));

    std::vector<std::string> n2(9, filaVacia());
    n2[1][8] = 'M';
    n2[1][18] = 'W';
    n2[1][28] = 'N';
    n2[1][38] = 'W';
    n2[7][15] = '#';
    n2[7][16] = '#';
    n2[7][40] = '#';
    n2[7][41] = '#';
    niveles.emplace_back(std::move(n2));

    std::vector<std::string> n3(10, filaVacia());
    n3[1][5] = 'N';
    n3[1][15] = 'M';
    n3[1][25] = 'W';
    n3[1][35] = 'X';
    n3[1][45] = 'W';
    n3[8][10] = '#';
    n3[8][11] = '#';
    n3[8][29] = '#';
    n3[8][30] = '#';
    n3[8][48] = '#';
    n3[8][49] = '#';
    niveles.emplace_back(std::move(n3));

    return niveles;
}
