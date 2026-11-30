#pragma once

#include "enemigo.h"

class EnemigoRaso : public Enemigo {
public:
    EnemigoRaso(Vector2D posicionInicial) : Enemigo(posicionInicial, 1)//le pasa al padre la posición y 
                                                                       //1 vida. 
                                                                        {
        columnaInicial = posicionInicial.x; //guarda dónde nació. para la regla de disparo.
        direccion = 1; //derecha, izquierda es -1
    }

    void mover(int cuadro) override {
        if (cuadro % 10 != 0) {//Solo es 0 en los cuadros 10, 20, 30... 
                               //En los demás cuadros la función sale sin hacer nada
            return;
        }
        int siguiente = posicion.x + direccion; //calcula a qué columna iría.
        //Si esa columna está dentro que heredó de Enemigo entonces avanza.
        if (columnaDentro(siguiente)) {
            posicion.x = siguiente;
        } else {
            posicion.y++;
            direccion = -direccion;
        }
    }

    bool debeDisparar(int cuadro) const override {
        return (cuadro + columnaInicial) % 60 == 0;

        //si nació en la columna 20, dispara cuando cuadro + 20
        //es múltiplo de 60, o sea en los cuadros 40, 100, 160...
    }

    int puntos() const override {
        return 10;
    }

    char simbolo() const override {
        return 'W';
    }

private:
    int columnaInicial;
    int direccion;
};

class EnemigoZigzag : public Enemigo {
public:
    EnemigoZigzag(Vector2D posicionInicial) : Enemigo(posicionInicial, 1) {
        direccion = 1;
        avancesSeguidos = 0;//avancesSeguidos, un contador de cuántos pasos lleva en la dirección actual.
    }

        void mover(int cuadro) override {
        if (cuadro % 5 != 0) {                  // 1. solo en los cuadros 5, 10, 15...
            return;
        }
        int siguiente = posicion.x + direccion;
        if (!columnaDentro(siguiente)) {        // 2. ¿choca con la pared?
            direccion = -direccion;             //    da la vuelta
            avancesSeguidos = 0;                //    el contador vuelve a 0
            return;                             //    y NO avanza ni baja
        }
        posicion.x = siguiente;                 // 3. avanza un paso
        avancesSeguidos++;                      //    y lo cuenta
        if (avancesSeguidos == 4) {             // 4. ¿ya van 4 pasos?
            direccion = -direccion;             //    da la vuelta
            posicion.y++;                       //    baja una fila
            avancesSeguidos = 0;                //    el contador vuelve a 0
        }
    }

    bool debeDisparar(int) const override {
        return false;
    }

    int puntos() const override {
        return 20;
    }

    char simbolo() const override {
        return 'M';
    }

private:
    int direccion;
    int avancesSeguidos;
};

class Nodriza : public Enemigo {
public:
    Nodriza(Vector2D posicionInicial) : Enemigo(posicionInicial, 3) {
        direccion = 1; // 3 vidas, le pasa a Enemigo, mirando a la derecha.
    }

        void mover(int cuadro) override {
        if (cuadro % 3 != 0) {                       // solo en los cuadros 3, 6, 9...
            return;
        }
        if (!columnaDentro(posicion.x + direccion)) { // si el siguiente paso cae fuera...
            direccion = -direccion;                   // ...primero da la vuelta
        }
        posicion.x += direccion;                      // y SIEMPRE avanza
    }

    bool debeDisparar(int cuadro) const override {
        return cuadro % 15 == 0;
    }

    int puntos() const override {
        return 100;
    }

    char simbolo() const override {
        return 'N';
    }

    void dibujar(Grilla<char>& pantalla) const override {
        if (pantalla.contiene(posicion.x, posicion.y)) {
            pantalla.at(posicion.x, posicion.y) = (vidas == 3) ? 'N' : 'n';
        }
        //Pero la nodriza tiene que cambiar de letra cuando la golpean, 
        //y eso el dibujar de Entidad no lo sabe hacer. Por eso la nodriza lo reemplaza con el suyo
    }

private:
    int direccion;
};
