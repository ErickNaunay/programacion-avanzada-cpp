# Diseño

## 1. Contenedores de enemigos y proyectiles

Elegí `std::vector<std::unique_ptr<Enemigo>>` y `std::vector<std::unique_ptr<Proyectil>>`. Cada cuadro los recorro enteros (mover, colisiones, dibujar), y el vector guarda los punteros juntos en memoria, así que recorrerlo es lo más barato. Para retirar los destruidos no borro dentro del ciclo: primero las colisiones solo marcan (`destruir()` deja las vidas en 0) y después `retirarDestruidos()` hace `erase(remove_if(...), end())`. `remove_if` corre al final lo que hay que borrar y `erase` lo saca de una vez, sin que ningún iterador quede invalidado mientras se usa. Los disparos que nacen en el paso 4 van a un vector aparte y se agregan al terminar el ciclo de enemigos.

Descarté `std::list`, que permite borrar en medio de un recorrido sin invalidar a los demás, porque cada nodo vive en otra parte de la memoria y no hace falta: nunca inserto en el medio. También descarté borrar con `it = v.erase(it)` dentro del ciclo de colisiones porque mezcla dos trabajos y es fácil equivocarse con el iterador; además cada `erase` en medio de un vector corre todo lo que sigue.

## 2. El candado de `ColaDeComandos`

El `std::mutex` protege la `std::queue<char>`: lo toman `agregar`, `sacar` y `tamano` con un `std::lock_guard`, que lo suelta solo al salir de la función, también si algo lanza. El hilo del teclado agrega mientras el hilo del juego saca. `push` y `pop` cambian el tamaño y los punteros internos del contenedor; sin el candado, las dos operaciones podrían intercalarse y la cola perdería teclas, leería una tecla a medio escribir o se corrompería. Eso es una carrera de datos, que en C++ es comportamiento indefinido, y ThreadSanitizer la reporta. En `sacar` el candado también cubre el par `empty()` y `front()`: si se soltara entre las dos, otro hilo podría cambiar la cola en medio.

Descarté una cola sin candado con atomics porque es mucho más difícil de escribir bien, y aquí llegan pocas teclas por segundo: el candado no se nota en el tiempo del cuadro.

## 3. Dueños de memoria

Todos los dueños son `std::unique_ptr`. `Juego` es el único dueño de los enemigos, los proyectiles y la nave; nadie más guarda punteros que vivan más allá de una función. Cuando `Juego` necesita encontrar un enemigo, `buscarEnemigo` devuelve un `std::optional` con el índice, no un puntero. Con un solo dueño, el enemigo se libera justo cuando el `erase` lo saca del vector, y al empezar oleada o partida `clear()` y `make_unique` reemplazan todo sin fugas. La memoria propia de `Grilla<T>` es el único `new[]`/`delete[]`, y la grilla no se copia, solo se mueve, para que dos objetos nunca liberen el mismo bloque.

Descarté `std::shared_ptr` porque no hay propiedad compartida: ningún objeto necesita mantener vivo a otro. Usarlo agregaría un contador atómico en cada copia y haría menos claro quién decide cuándo muere cada entidad.
