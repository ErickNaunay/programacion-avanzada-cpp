# Diseño de Invasores

## 1. Enemigos y proyectiles

Los enemigos se guardan en un `std::vector<std::unique_ptr<Enemigo>>`.
Esto permite guardar distintos tipos de enemigos en el mismo contenedor y
recorrerlos mediante polimorfismo.

Los proyectiles se guardan en un `std::vector<ProyectilActivo>`.
Cada `ProyectilActivo` contiene un `std::unique_ptr<Entidad>` y un indicador
que dice si pertenece al jugador.

Los objetos destruidos se eliminan usando `std::remove_if` seguido de
`erase`, evitando utilizar iteradores que quedaron invalidados.

La alternativa era guardar enemigos y proyectiles directamente como objetos
concretos, pero eso dificultaría trabajar a través de las clases base y
perdería el comportamiento polimórfico.

## 2. ColaDeComandos

`ColaDeComandos` protege su cola con un `std::mutex`.

Cada operación utiliza `std::lock_guard`, que toma el candado al entrar en la
operación y lo libera automáticamente al salir.

Sin el mutex, dos hilos podrían modificar la cola simultáneamente. Eso sería
un data race y podría provocar pérdida o corrupción de teclas.

## 3. Propiedad de memoria

`Juego` es el único dueño de sus enemigos y proyectiles, por eso se utiliza
`std::unique_ptr`.

No se necesita `std::shared_ptr` porque ningún objeto necesita tener varios
dueños.

Cuando un `unique_ptr` se elimina de su contenedor, el objeto que posee se
libera automáticamente.

La única memoria administrada manualmente está dentro de `Grilla<T>`, porque
el proyecto requiere utilizar `new[]`, `delete[]`, RAII y movimiento.