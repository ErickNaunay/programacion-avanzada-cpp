# Decisiones de Diseño — Invasores

## 1. Contenedores para enemigos y proyectiles, y retiro de destruidos
* **Elección:** `std::vector<std::unique_ptr<Enemigo>>` y `std::vector<std::unique_ptr<Proyectil>>`, retirando los destruidos al final de cada cuadro con `std::erase_if` (C++20).
* **Alternativa descartada:** `std::list<std::unique_ptr<...>>` borrando elementos dentro del ciclo con `erase(it)`.
* **Justificación:** En cada cuadro se recorren todas las entidades secuencialmente para moverlas, resolver colisiones y dibujarlas. `std::vector` mantiene los punteros en memoria contigua, mejorando la localidad de caché frente a los nodos dispersos de `std::list`. Además, `std::erase_if` compacta el vector en una sola pasada $O(n)$ sin riesgo de invalidar iteradores durante los recorridos de actualización o colisión.

## 2. Protección del candado en `ColaDeComandos`
* **Elección:** Un `std::mutex` interno adquirido mediante `std::lock_guard<std::mutex>` en `agregar()`, `sacar()` y `vacia()` sobre un `std::deque<char>`.
* **Alternativa descartada:** Un `std::deque<char>` sin sincronización o usar `std::atomic<char>` para una sola tecla.
* **Justificación:** `std::deque` modifica punteros internos y contadores de tamaño tanto al insertar por detrás (`push_back`) como al extraer por delante (`pop_front`). Sin el candado ocurriría una condición de carrera (*data race*) entre el hilo lector del teclado y el hilo principal del juego, provocando corrupción de memoria o pérdida de teclas. Un solo `std::atomic<char>` habría sobrescrito teclas cuando el usuario presiona varias entre dos cuadros.

## 3. Propiedad exclusiva con `std::unique_ptr`
* **Elección:** `Juego` es el único dueño de los enemigos y proyectiles mediante `std::unique_ptr`.
* **Alternativa descartada:** `std::shared_ptr` o punteros crudos (`Enemigo*`).
* **Justificación:** Cada enemigo y proyectil pertenece estrictamente a la partida actual; al morir o cambiar de oleada debe destruirse inmediatamente sin que ninguna otra clase conserve referencias pendientes. `std::unique_ptr` expresa propiedad exclusiva con costo nulo en tiempo de ejecución frente al conteo atómico de referencias de `std::shared_ptr`, y libera automáticamente la memoria polimórfica gracias al destructor virtual de `Entidad`.