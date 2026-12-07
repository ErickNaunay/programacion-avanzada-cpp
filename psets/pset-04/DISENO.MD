# Decisiones de diseño

## 1. Contenedores de enemigos y proyectiles

Elegí `std::vector<std::unique_ptr<Enemigo>>` para los enemigos y `std::vector<std::unique_ptr<Proyectil>>` para los proyectiles.

Descarté guardar los objetos por valor porque los enemigos pertenecen a una jerarquía polimórfica. Guardarlos por valor podría provocar *object slicing* y perder el comportamiento específico de cada clase derivada.

Los objetos destruidos se retiran utilizando el patrón `erase` junto con `std::remove_if`. De esta manera no elimino elementos manualmente mientras recorro el contenedor y evito trabajar con iteradores invalidados.

## 2. ColaDeComandos y concurrencia

El `std::mutex` protege el contenedor interno de `ColaDeComandos`. Cada operación pública que accede al contenedor utiliza un `std::lock_guard<std::mutex>`.

Esto permite que el hilo encargado de leer el teclado pueda agregar comandos al mismo tiempo que el hilo principal los retira sin que ambos modifiquen el contenedor simultáneamente.

Descarté dejar el contenedor sin protección porque existiría un *data race*. En ese caso podrían perderse teclas, leerse datos inconsistentes o incluso corromperse la estructura interna del contenedor.

## 3. Propiedad de memoria

La clase `Juego` es la propietaria exclusiva de los enemigos y proyectiles, por lo que utiliza `std::unique_ptr`.

Descarté `std::shared_ptr` porque no existe propiedad compartida: ninguna otra clase necesita mantener con vida esas entidades después de que `Juego` las elimine.

El uso de `std::unique_ptr` además permite liberar automáticamente la memoria cuando un enemigo o proyectil sale del contenedor.

`Grilla<T>` es la única clase que administra memoria manualmente mediante `new[]` y `delete[]`, tal como exige el enunciado. Su destructor libera el bloque reservado y sus operaciones de movimiento transfieren la propiedad de esa memoria sin copiarla.