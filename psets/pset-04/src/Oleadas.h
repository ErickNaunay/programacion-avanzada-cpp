#pragma once

#include <string>
#include <vector>

inline std::vector<std::vector<std::string>> crearOleadas() {
    std::vector<std::vector<std::string>> oleadas;

    // Oleada 1: enemigos basicos y tres grupos de bunkeres.
    std::vector<std::string> primera(18, std::string(60, ' '));
    primera[1][11] = 'W';
    primera[1][23] = 'W';
    primera[1][35] = 'W';
    primera[2][17] = 'M';
    primera[2][43] = 'M';
    for (int x = 9; x <= 14; ++x) primera[15][x] = '#';
    for (int x = 27; x <= 32; ++x) primera[15][x] = '#';
    for (int x = 45; x <= 50; ++x) primera[15][x] = '#';
    oleadas.push_back(primera);

    // Oleada 2: aparece la nodriza (N).
    std::vector<std::string> segunda(18, std::string(60, ' '));
    segunda[1][10] = 'W';
    segunda[1][49] = 'W';
    segunda[2][20] = 'M';
    segunda[2][39] = 'M';
    segunda[3][30] = 'N';
    segunda[15][14] = '#';
    segunda[15][15] = '#';
    segunda[15][30] = '#';
    segunda[15][31] = '#';
    segunda[15][44] = '#';
    segunda[15][45] = '#';
    oleadas.push_back(segunda);

    // Oleada 3: aparece el enemigo especial /tp (T).
    std::vector<std::string> tercera(18, std::string(60, ' '));
    tercera[0][29] = 'T';
    tercera[2][9] = 'W';
    tercera[2][50] = 'W';
    tercera[3][15] = 'M';
    tercera[3][44] = 'M';
    for (int x = 8; x <= 13; ++x) tercera[15][x] = '#';
    for (int x = 28; x <= 33; ++x) tercera[15][x] = '#';
    for (int x = 47; x <= 52; ++x) tercera[15][x] = '#';
    oleadas.push_back(tercera);

    return oleadas;
}
