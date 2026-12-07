#pragma once

#include <string>
#include <vector>

// Las oleadas del juego. Cada texto es una fila del campo, desde la fila 0,
// y mide exactamente 60 caracteres.
inline std::vector<std::vector<std::string>> oleadasDelJuego() {
    return {
        // Oleada 1
        {
            "          M                   M                   M         ",
            "      W     W     W     W     W     W     W     W     W     ",
            "                                                            ",
            "         W     W     W     W     W     W     W     W        ",
            "                                                            ",
            "                                                            ",
            "                                                            ",
            "                                                            ",
            "                                                            ",
            "                                                            ",
            "                                                            ",
            "                                                            ",
            "                                                            ",
            "                                                            ",
            "      #####         #####          #####         #####      ",
            "      #####         #####          #####         #####      ",
        },
        // Oleada 2
        {
            "     N                                                      ",
            "        M           M           M           M               ",
            "      W     W     W     W     W     W     W     W     W     ",
            "                                                            ",
            "              M                       M                     ",
            "                                                            ",
            "                                                            ",
            "                                                            ",
            "                                                            ",
            "                                                            ",
            "                                                            ",
            "                                                            ",
            "                                                            ",
            "                                                            ",
            "          #####             #####             #####         ",
            "          #####             #####             #####         ",
        },
        // Oleada 3
        {
            "                                                  N         ",
            "            M                             M                 ",
            "     P              P              P              P         ",
            "                                                            ",
            "      W       W       W       W       W       W       W     ",
            "                                                            ",
            "                                                            ",
            "                                                            ",
            "                                                            ",
            "                                                            ",
            "                                                            ",
            "                                                            ",
            "                                                            ",
            "                                                            ",
            "      #####         #####          #####         #####      ",
            "      #####         #####          #####         #####      ",
        },
    };
}
