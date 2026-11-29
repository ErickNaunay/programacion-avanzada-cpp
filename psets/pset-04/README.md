# Invasores

Proyecto final de Programación Avanzada en C++.

El programa implementa un juego de naves que funciona directamente en la terminal.

## Compilar

Desde `psets/pset-04`:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
```

## Jugar

```bash
./build/invasores
```

Controles:

- `a` o `A`: mover la nave a la izquierda.
- `d` o `D`: mover la nave a la derecha.
- espacio: disparar.
- `r` o `R`: comenzar otra partida cuando la anterior terminó.
- `q` o `Q`: salir.

## Pruebas

```bash
ctest --test-dir build --output-on-failure
```

El proyecto tiene 15 pruebas de GoogleTest que cubren las estructuras principales, excepciones, movimientos, colisiones y concurrencia.

## Simulación

```bash
./build/simulacion
```

La simulación utiliza dos hilos. Un hilo genera un guion de más de 2000 teclas y el hilo principal ejecuta 3000 cuadros.

Al terminar, las cantidades de teclas enviadas y procesadas deben coincidir y debe imprimirse:

```text
Cuadra
```

## AddressSanitizer y UBSan

```bash
cmake -S . -B build-asan -DCMAKE_BUILD_TYPE=Debug -DCON_SANITIZERS=ON
cmake --build build-asan
./build-asan/simulacion
ctest --test-dir build-asan --output-on-failure
```

AddressSanitizer ayuda a detectar errores de memoria y UBSan ayuda a detectar comportamiento indefinido.

## ThreadSanitizer

```bash
cmake -S . -B build-tsan -DCMAKE_BUILD_TYPE=Debug -DCON_TSAN=ON
cmake --build build-tsan
./build-tsan/simulacion
ctest --test-dir build-tsan --output-on-failure
```

ThreadSanitizer se utiliza para detectar data races entre hilos.

## Extensión propia

Mi extensión es `EnemigoFantasma`, representado con el carácter `X`.

Tiene 2 vidas y vale 50 puntos. Se mueve horizontalmente cada 4 cuadros. Cuando intenta salir por un borde cambia de dirección y baja una fila.

Dispara cada 30 cuadros.

El enemigo aparece en la tercera oleada.