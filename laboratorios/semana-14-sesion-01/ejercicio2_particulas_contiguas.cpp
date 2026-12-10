
#include <iostream>
#include <vector>


const int PARTICULAS = 300000;
const int CUADROS = 600;

class Particula {
public:
    Particula(float x0, float y0, float vx0, float vy0) {
        x = x0;
        y = y0;
        vx = vx0;
        vy = vy0;
    }

    void actualizar(float dt) {
        vy -= 9.8f * dt;
        x += vx * dt;
        y += vy * dt;
        if (y < 0) {
            y = -y;
            vy = -vy * 0.5f;
        }
    }

    float getY() {
        return y;
    }

private:
    float x;
    float y;
    float vx;
    float vy;
};

int main() {
    // TODO 1: crear el vector y agregar las particulas.
    std::vector<Particula> particulas;
    particulas.reserve(PARTICULAS);

    for (int i = 0; i < PARTICULAS; i++) {
        float x = 0.0f;
        float y = 100.0f;
        float vx = (i % 100) * 0.1f;
        float vy = (i % 50) * 0.2f;

        particulas.push_back(Particula(x, y, vx, vy));
    }

    // TODO 2: actualizar todas las particulas durante los cuadros.
    float dt = 1.0f / 60.0f;

    for (int cuadro = 0; cuadro < CUADROS; cuadro++) {
        for (int i = 0; i < PARTICULAS; i++) {
            particulas[i].actualizar(dt);
        }
    }

    // TODO 3: calcular la altura promedio.
    float suma = 0.0f;

    for (int i = 0; i < PARTICULAS; i++) {
        suma += particulas[i].getY();
    }

    float promedio = suma / PARTICULAS;

    std::cout << "Altura promedio: " << promedio << std::endl;

    return 0;
}
