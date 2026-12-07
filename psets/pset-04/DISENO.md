# Decisiones del diseño

**1. Enemigos y proyectiles.** Guardo ambos en `std::vector` con
`std::unique_ptr`. Los recorro completos en cada cuadro y agrego objetos al
final. Quito los destruidos con `std::remove_if` seguido de `erase`. No elegí
`std::list` porque no necesito borrar por un iterador mientras recorro la lista,
y `vector` es más simple para este caso.

**2. Candado de la cola.** `ColaDeComandos` usa `std::queue<char>` con un
`std::mutex`. En `agregar`, `sacar` y `estaVacia` uso `std::lock_guard` para
proteger la cola: el hilo del teclado escribe y el del juego lee. No elegí
usar la cola sin candado: dos hilos podrían modificar su estado a la vez,
provocando pérdida de teclas o comportamiento indefinido.

**3. Propiedad de memoria.** Cada enemigo y cada proyectil tiene un solo dueño:
`Juego`, por eso uso `std::unique_ptr` y `std::make_unique`. No usé
`std::shared_ptr`, porque nadie necesita compartir esa propiedad.
`Grilla<T>` es la excepción obligatoria: reserva con `new[]` y libera con
`delete[]` en su destructor (RAII). Además prohíbe copiar y permite mover,
para que nunca haya dos objetos dueños del mismo arreglo.
