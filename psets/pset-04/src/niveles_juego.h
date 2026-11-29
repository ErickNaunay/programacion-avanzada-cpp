#pragma once

#include <string>
#include <vector>

inline std::vector<std::vector<std::string>> crearNivelesDelJuego() {
    std::vector<std::vector<std::string>> niveles;

    std::vector<std::string> nivel1(4, std::string(60, ' '));
    nivel1[1][10] = 'W';
    nivel1[1][20] = 'W';
    nivel1[1][30] = 'M';
    nivel1[3][15] = '#';
    nivel1[3][16] = '#';
    nivel1[3][17] = '#';

    std::vector<std::string> nivel2(5, std::string(60, ' '));
    nivel2[1][8] = 'M';
    nivel2[1][25] = 'N';
    nivel2[2][40] = 'W';
    nivel2[4][20] = '#';
    nivel2[4][21] = '#';
    nivel2[4][22] = '#';

    std::vector<std::string> nivel3(6, std::string(60, ' '));
    nivel3[1][5] = 'X';
    nivel3[1][20] = 'N';
    nivel3[2][35] = 'M';
    nivel3[2][50] = 'W';
    nivel3[5][27] = '#';
    nivel3[5][28] = '#';
    nivel3[5][29] = '#';
    nivel3[5][30] = '#';

    niveles.push_back(nivel1);
    niveles.push_back(nivel2);
    niveles.push_back(nivel3);

    return niveles;
}