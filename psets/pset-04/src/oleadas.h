#pragma once

#include <string>
#include <vector>

// Las oleadas del juego. Cada texto es una fila del campo (60 caracteres),
// empezando por la fila 0. W = raso, M = zigzag, N = nodriza,
// B = bombardero (la extension), # = bunker.
inline std::vector<std::vector<std::string>> oleadasDelJuego() {
    return {
        // Oleada 1
        {
            "                                                            ",
            "                                                            ",
            "          W   W   W   W   W   W   W   W   W   W   W         ",
            "                                                            ",
            "            W   W   W   W   W   W   W   W   W   W           ",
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
            "        #####        #####        #####        #####        ",
            "        #####        #####        #####        #####        ",
        },
        // Oleada 2
        {
            "                                                            ",
            "     N                                                      ",
            "                                                            ",
            "              M   M   M   M   M   M   M   M   M             ",
            "                                                            ",
            "          W   W   W   W   W   W   W   W   W   W   W         ",
            "                                                            ",
            "                                                            ",
            "                                                            ",
            "                                                            ",
            "                                                            ",
            "                                                            ",
            "                                                            ",
            "                                                            ",
            "                                                            ",
            "        #####        #####        #####        #####        ",
            "        #####        #####        #####        #####        ",
        },
        // Oleada 3
        {
            "                                                            ",
            "     N                                  B                   ",
            "                                                            ",
            "                B      B      B      B      B               ",
            "                                                            ",
            "              M   M   M   M   M   M   M   M   M             ",
            "                                                            ",
            "          W   W   W   W   W   W   W   W   W   W   W         ",
            "                                                            ",
            "                                                            ",
            "                                                            ",
            "                                                            ",
            "                                                            ",
            "                                                            ",
            "                                                            ",
            "        #####        #####        #####        #####        ",
            "        #####        #####        #####        #####        ",
        },
    };
}
