#pragma once

#include "enemigo.h"

class Bombardero : public Enemigo {// se hereda de enemigo
public:
    Bombardero(Vector2D posicionInicial) : Enemigo(posicionInicial, 2) {   // 2 vidas
        direccion = 1;
    }

    void mover(int cuadro) override {
        int pausa = (vidas == 2) ? 8 : 4;      // ¿intacto? cada 8 cuadros. herido cada 4
        if (cuadro % pausa != 0) {
            return;
        }
        if (!columnaDentro(posicion.x + direccion)) {
            direccion = -direccion;            // rebota igual que la nodriza
        }
        posicion.x += direccion;
    }

    bool debeDisparar(int cuadro) const override { return cuadro % 20 == 0; }
    int puntos() const override { return 50; }
    char simbolo() const override { return 'B'; }
private:
    int direccion;
};
