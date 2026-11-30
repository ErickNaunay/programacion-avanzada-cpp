# Invasores — Proyecto Final (PSet 4)

Juego tipo *Space Invaders* en terminal de 60×20 caracteres implementado en C++20 con concurrencia, RAII, polimorfismo y pruebas automatizadas con GoogleTest.

## Compilación y ejecución

### Compilación estándar (Debug)

    cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
    cmake --build build
    ./build/invasores
    ./build/simulacion
    ctest --test-dir build --output-on-failure

### Con AddressSanitizer y UBSan

    cmake -S . -B build-asan -DCMAKE_BUILD_TYPE=Debug -DCON_SANITIZERS=ON
    cmake --build build-asan
    ./build-asan/simulacion
    ctest --test-dir build-asan --output-on-failure

### Con ThreadSanitizer

    cmake -S . -B build-tsan -DCMAKE_BUILD_TYPE=Debug -DCON_TSAN=ON
    cmake --build build-tsan
    ./build-tsan/simulacion
    ctest --test-dir build-tsan --output-on-failure

## Controles del juego

* `A` / `a`: Mover la nave una columna a la izquierda.
* `D` / `d`: Mover la nave una columna a la derecha.
* `Espacio`: Disparar (cadencia mínima de 5 cuadros).
* `R` / `r`: Reiniciar partida una vez ganada o perdida.
* `Q` / `q`: Salir del juego y mostrar métricas de rendimiento.

## Extensión propia: `EnemigoInterceptor` (`V`)

* **Símbolo:** `V`
* **Vidas:** 2
* **Puntaje al destruirse:** 50 puntos
* **Movimiento:** Avanza una columna cada 4 cuadros (más rápido que el Raso y el Zigzag). Al alcanzar un borde lateral del campo, baja una fila e invierte su dirección horizontal.
* **Disparo:** Dispara un proyectil enemigo (`!`) cada 25 cuadros.
* **Aparición:** Presente en las oleadas 2 y 3.