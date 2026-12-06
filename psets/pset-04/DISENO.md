# Decisiones de diseno

1. Guardo enemigos y proyectiles en `std::vector<std::unique_ptr<...>>`. El vector permite recorrerlos en cada cuadro y `std::erase_if` retira los destruidos sin usar un iterador invalidado. Una lista tambien permitiria borrar mientras se recorre, pero aqui no necesito insertar en medio.

2. `ColaDeComandos` protege con un `std::mutex` tanto agregar una tecla como mirar y sacar la primera. Sin el candado, el hilo del teclado y el del juego podrian modificar la cola a la vez, perder teclas o dañar su memoria interna.

3. `Juego` es dueno de los proyectiles y del nivel actual; ese `Nivel` es dueno de sus enemigos. `std::unique_ptr` expresa cada propiedad y destruye los objetos al retirarlos. No uso `std::shared_ptr` porque ninguno necesita dos duenos.
