# Diseño de Invasores

## 1. Contenedores de enemigos y proyectiles

**Elegí:** `std::vector<std::unique_ptr<Enemigo>>` y `std::vector<std::unique_ptr<Proyectil>>`. Durante las colisiones no borro nada: solo marco lo destruido con `recibirImpacto()`. Al final del cuadro retiro todo lo marcado de una vez con `std::erase_if`.

**Descarté:** `std::list`, y borrar cada elemento en el momento en que se destruye.

**Por qué:** en cada cuadro los dos contenedores se recorren completos varias veces (mover, disparar, colisiones, dibujar), y borrar es raro. El `vector` guarda los punteros juntos en memoria, así que recorrerlo es rápido y simple; la ventaja de `list` (borrar en el medio sin mover nada) aquí casi no se usa. Además, borrar con `erase` dentro del mismo ciclo que recorre el vector invalida el iterador del ciclo y lleva a comportamiento indefinido. Marcar primero y borrar después con `std::erase_if` evita ese problema y deja el ciclo de colisiones fácil de leer.

## 2. El candado de la `ColaDeComandos`

**Elegí:** un `std::queue<char>` protegido por un `std::mutex`, con un `std::lock_guard` en cada operación (`agregar`, `sacar` y `tamanio`). `sacar` devuelve un `std::optional<char>`, vacío si no hay teclas.

**Descarté:** una cola sin candado, o un candado solo en `agregar`.

**Por qué:** la cola la usan dos hilos al mismo tiempo: el del teclado hace `push` y el del juego hace `front` y `pop`. Sin el candado, los dos modifican a la vez los datos internos de la `queue` (una *data race*): se pueden perder o duplicar teclas, leer basura o corromper la memoria, y ThreadSanitizer lo reporta. Proteger solo `agregar` no alcanza, porque la carrera es entre `agregar` y `sacar`. El `lock_guard` suelta el candado al salir de la función por cualquier camino, incluso por una excepción, así que no se puede olvidar de soltarlo. Hacer `empty`, `front` y `pop` dentro del mismo candado evita que otro hilo cambie la cola entre esas tres operaciones.

## 3. Propiedad de la memoria con `std::unique_ptr`

**Elegí:** `std::unique_ptr` para cada enemigo y cada proyectil, creados con `std::make_unique`. El único dueño es el vector de `Juego`. El resto vive como atributo (la nave, su arma, el marcador, los búnkeres) o como variable local. El único `new[]`/`delete[]` está dentro de `Grilla<T>`.

**Descarté:** `std::shared_ptr` y los punteros crudos con `new`/`delete`.

**Por qué:** cada enemigo o proyectil tiene exactamente un dueño y nadie más lo guarda: cuando `Juego` lo saca del vector, deja de existir. `unique_ptr` expresa justo eso, sin el costo del contador de referencias de `shared_ptr`, que solo hace falta cuando varios dueños comparten un objeto. Con punteros crudos habría que acordarse de hacer `delete` en cada camino (al destruir un enemigo, al cambiar de oleada o si una excepción atraviesa el ciclo), y es fácil tener fugas o liberar dos veces. Como los guardo como `unique_ptr<Enemigo>`, el destructor virtual de las bases hace que al liberarlos se llame el destructor de la clase real (`Nodriza`, `Bombardero`...).