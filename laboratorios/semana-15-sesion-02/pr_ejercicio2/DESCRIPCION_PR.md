# Pull Request #15: dos cocineros atienden la cola de pedidos

**Autor:** Tomás. **Revisores:** tú y tu pareja.

Los pedidos de la caja entran a una cola, y dos cocineros (dos hilos) los sacan y los atienden. `atenderTurno` arma el turno, arranca a los cocineros, deja todos los pedidos en la cola, cierra el turno y devuelve cuántos pedidos se atendieron. Las tres pruebas pasan.

```
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
ctest --test-dir build --output-on-failure
```

Archivos: `cocina.h`, `test_cocina.cpp`, `CMakeLists.txt`.
