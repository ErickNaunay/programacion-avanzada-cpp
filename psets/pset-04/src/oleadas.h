#pragma once

#include <string>
#include <vector>

// Cada fila tiene exactamente 60 columnas. La ultima fila queda libre para la nave.
inline std::vector<std::vector<std::string>> crearOleadas() {
    std::vector<std::vector<std::string>> oleadas;

    std::vector<std::string> primera(10, std::string(60, ' '));
    for (int x = 12; x <= 48; x += 6) {
        primera[2][x] = 'W';
        primera[5][x] = 'M';
    }
    for (int x = 10; x <= 50; x += 10) {
        primera[9][x] = '#';
    }
    oleadas.push_back(primera);

    std::vector<std::string> segunda(12, std::string(60, ' '));
    segunda[1][30] = 'N';
    for (int x = 8; x <= 52; x += 4) {
        segunda[4][x] = 'W';
        segunda[7][x] = 'S';
    }
    for (int x = 15; x <= 45; x += 6) {
        segunda[11][x] = '#';
    }
    oleadas.push_back(segunda);

    std::vector<std::string> tercera(14, std::string(60, ' '));
    tercera[1][25] = 'N';
    tercera[1][35] = 'N';
    for (int x = 6; x <= 54; x += 6) {
        tercera[4][x] = 'S';
        tercera[7][x] = 'M';
        tercera[10][x] = 'W';
    }
    for (int x = 8; x <= 52; x += 4) {
        tercera[13][x] = '#';
    }
    oleadas.push_back(tercera);

    return oleadas;
}
