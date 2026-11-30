# Invasores

Juego de naves para la terminal, hecho en C++20. Proyecto final (PSet 4) de Programación Avanzada en C++.

## Cómo compilar

Desde `psets/pset-04/`, dentro del devcontainer del curso:

```
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
```

Esto genera tres ejecutables:

| Ejecutable | Qué es |
|---|---|
| `./build/invasores` | El juego |
| `./build/simulacion` | La lógica del juego sin terminal, con dos hilos, para correrla con sanitizers |
| `./build/pruebas` | Las pruebas de GoogleTest (se corren con `ctest --test-dir build --output-on-failure`) |

Con sanitizers:

```
cmake -S . -B build-asan -DCMAKE_BUILD_TYPE=Debug -DCON_SANITIZERS=ON
cmake --build build-asan
./build-asan/simulacion
ctest --test-dir build-asan

cmake -S . -B build-tsan -DCMAKE_BUILD_TYPE=Debug -DCON_TSAN=ON
cmake --build build-tsan
./build-tsan/simulacion
ctest --test-dir build-tsan
```

**Nota sobre ThreadSanitizer:** en kernels recientes, el ThreadSanitizer de GCC 13 puede caerse al arrancar con `FATAL: ThreadSanitizer: unexpected memory mapping`, antes de ejecutar el programa. Es una incompatibilidad con la aleatorización de direcciones (ASLR) del kernel, no una *data race*. Se evita corriendo sin ASLR:

```
setarch $(uname -m) -R ./build-tsan/simulacion
setarch $(uname -m) -R ctest --test-dir build-tsan
```

## Cómo jugar

```
./build/invasores
```

| Tecla | Acción |
|---|---|
| `a` / `A` | Mover la nave una columna a la izquierda |
| `d` / `D` | Mover la nave una columna a la derecha |
| espacio | Disparar (como máximo una vez cada 5 cuadros) |
| `r` / `R` | Con la partida terminada, empezar otra |
| `q` / `Q` | Salir |

La nave (`A`) está en la fila de abajo y tiene 3 vidas. Hay que destruir a todos los enemigos de cada oleada. Son 3 oleadas: si destruyes la última, ganas. Pierdes si te quedas sin vidas o si un enemigo llega a la fila de la nave. Los búnkeres (`#`, `+`, `.`) frenan los disparos de los dos lados y se gastan con cada impacto.

Al salir con `q`, el programa muestra cuántos cuadros se jugaron, el tiempo promedio y el peor tiempo por cuadro, y el mejor puntaje de las partidas terminadas.

## Enemigos

| Símbolo | Nombre | Vidas | Puntos | Movimiento | Disparo |
|---|---|---|---|---|---|
| `W` | Raso | 1 | 10 | Una columna cada 10 cuadros; en el borde baja una fila y cambia de dirección | Cuando `(cuadro + columna inicial)` es múltiplo de 60 |
| `M` | Zigzag | 1 | 20 | Una columna cada 5 cuadros; cada 4 avances baja y cambia de dirección | No dispara |
| `N` / `n` | Nodriza | 3 | 100 | Una columna cada 3 cuadros, rebota en los bordes, nunca baja | Cada 15 cuadros |
| `B` | **Bombardero** (mi extensión) | 2 | 50 | Ver abajo | Cada 20 cuadros |

## Mi extensión: el Bombardero (`B`)

El Bombardero es un enemigo resistente que **se enfurece** cuando lo golpean:

- Tiene **2 vidas** y vale **50 puntos**.
- Avanza una columna cada **8 cuadros**, empezando hacia la derecha. En el borde rebota y avanza hacia el otro lado, **sin bajar**.
- Dispara un proyectil hacia abajo cada **20 cuadros**.
- Después del primer impacto **se enfurece**: se mueve el doble de rápido, una columna cada **4 cuadros**.
- En los niveles se escribe con el carácter `B`. Aparece en la oleada 3.

Para agregarlo no se tocó `Juego`: solo se creó su clase en `src/bombardero.h` y se agregó `case 'B'` en la fábrica de `src/fabrica_enemigos.h`, que es el único lugar donde un carácter del nivel se convierte en enemigo.

## Oleadas

Están en `src/oleadas.h`:

1. Dos filas de rasos (`W`) y cuatro búnkeres.
2. Una nodriza (`N`), una fila de zigzags (`M`) y una fila de rasos.
3. Nodriza, bombarderos (`B`), zigzags y rasos.

## Archivos

| Archivo | Contenido |
|---|---|
| `src/vector2d.h` | `Vector2D` |
| `src/grilla.h` | `Grilla<T>` |
| `src/interfaces.h` | `Dibujable` y `Colisionable` |
| `src/entidad.h` | `Entidad` |
| `src/enemigo.h`, `src/enemigos.h`, `src/bombardero.h` | `Enemigo` y los cuatro enemigos |
| `src/fabrica_enemigos.h` | Convierte un carácter del nivel en un enemigo |
| `src/nivel.h` | `Nivel` |
| `src/arma.h`, `src/proyectil.h`, `src/nave_jugador.h` | `Arma`, `Proyectil` y `NaveJugador` |
| `src/marcador.h` | `Marcador` |
| `src/cola_de_comandos.h` | `ColaDeComandos` |
| `src/juego.h` | `Juego` |
| `src/oleadas.h` | Las 3 oleadas |
| `src/constantes.h` | Tamaño del campo, vidas y cadencia |
| `src/main.cpp` | El juego en la terminal, con `ModoTerminal` y el hilo del teclado |
| `src/simulacion.cpp` | La simulación con dos hilos |
| `tests/` | 54 pruebas de GoogleTest |