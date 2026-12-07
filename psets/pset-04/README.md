# Invasores

Juego de naves para la terminal, proyecto final del curso. El enunciado está en `ENUNCIADO.md`.

## Compilar y correr

Desde `psets/pset-04/`, en el devcontainer:

```
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
./build/invasores
./build/simulacion
ctest --test-dir build --output-on-failure
```

Con AddressSanitizer y UBSan se agrega `-DCON_SANITIZERS=ON` y se compila en `build-asan`; con ThreadSanitizer, `-DCON_TSAN=ON` en `build-tsan`.

## Cómo se juega

La nave `A` está abajo. `a` y `d` la mueven, espacio dispara (un disparo cada 5 cuadros), `q` sale. Cuando la partida termina, `r` empieza otra. Hay tres oleadas: se gana al limpiar la tercera y se pierde si la nave se queda sin vidas o si un enemigo llega a la última fila. Al salir el programa imprime los tiempos por cuadro y el mejor puntaje.

Enemigos: `W` raso (10 puntos), `M` zigzag (20), `N` nodriza (3 vidas, 100, se dibuja `n` cuando ya recibió un impacto) y `P` patrulla, que es la extensión. Los búnkeres pasan de `#` a `+` a `.` y desaparecen.

## La extensión: la patrulla `P`

La patrulla cuida un tramo de 8 columnas que empieza en su columna inicial. Cada 4 cuadros avanza una columna hacia la derecha hasta el final del tramo, vuelve hasta el inicio y, cada vez que termina una vuelta completa, baja una fila. Si el borde del campo corta el tramo, se da vuelta en el borde. Aguanta 2 impactos, vale 40 puntos y dispara cada 25 cuadros.

Aparece en la oleada 3. Para agregarla solo se escribió `src/patrulla.h` y se tocaron las dos funciones de `src/fabrica_enemigos.h`, que es donde un carácter del nivel se convierte en enemigo. `Juego` y `Nivel` no cambiaron: `Nivel` le pregunta a la fábrica qué caracteres son enemigos.

## Archivos

| Archivo | Contenido |
|---|---|
| `src/vector2d.h`, `src/grilla.h` | `Vector2D` y la plantilla `Grilla<T>` |
| `src/interfaces.h`, `src/entidad.h` | `Dibujable`, `Colisionable` y la base abstracta `Entidad` |
| `src/enemigo.h` y uno por enemigo | `Enemigo`, `EnemigoRaso`, `EnemigoZigzag`, `Nodriza`, `Patrulla` |
| `src/proyectil.h`, `src/nave_jugador.h`, `src/arma.h` | Proyectiles, la nave y su arma |
| `src/fabrica_enemigos.h` | De carácter a enemigo |
| `src/nivel.h`, `src/oleadas.h` | Lectura y validación de oleadas, y las tres oleadas |
| `src/marcador.h`, `src/cola_de_comandos.h` | Puntajes y la cola de teclas entre hilos |
| `src/juego.h` | La partida completa |
| `src/main.cpp` | `ModoTerminal`, el hilo del teclado y el ciclo con pausa |
| `src/simulacion.cpp` | 3000 cuadros sin terminal con un guion de 5400 teclas |
