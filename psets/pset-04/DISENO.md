# Decisiones de diseño — Invasores

## 1. Contenedores y eliminación de entidades

Utilicé `std::vector<std::unique_ptr<Enemigo>>` y `std::vector<std::unique_ptr<Proyectil>>` para almacenar los elementos dinámicos del videojuego. Elegí vectores porque el juego necesita recorrer todas las entidades en cada cuadro. Descarté `std::list` porque sus elementos no se almacenan de manera contigua y no necesito mantener iteradores después de eliminar elementos.

Para retirar las entidades destruidas utilizo `std::erase_if`, evitando acceder a iteradores invalidados durante la eliminación.

## 2. Sincronización de la cola de comandos

La clase `ColaDeComandos` utiliza `std::queue<char>` para procesar las teclas en orden FIFO. Un `std::mutex` protege todas las operaciones mediante `std::lock_guard`.

Descarté una cola sin sincronización porque el hilo del teclado y el hilo principal podrían modificar o consultar simultáneamente el contenedor, provocando condiciones de carrera, pérdida de teclas o comportamiento indefinido.

## 3. Propiedad y administración de memoria

Utilicé `std::unique_ptr` porque cada enemigo y proyectil tiene un único propietario: la clase `Juego`. Durante la construcción de una oleada, `Nivel` transfiere la propiedad de los enemigos al juego mediante movimiento.

Descarté `std::shared_ptr` porque las entidades no necesitan propiedad compartida. Los punteros inteligentes permiten liberar automáticamente la memoria al eliminar entidades, cambiar de oleada o terminar el programa.

La clase `Grilla<T>` administra directamente su bloque de memoria mediante RAII y permite transferirlo mediante movimiento, pero no copiarlo.