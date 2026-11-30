# Pull Request #14: inventario de la cafetería con historial de precios

**Autora:** Daniela. **Revisor:** tú.

Agrega el inventario de la cafetería: los productos (con las bebidas, que cuestan 50% más si son grandes), el stock de cada uno y un historial de precios por producto para calcular el promedio. Incluye cuatro pruebas, todas en verde.

```
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
ctest --test-dir build --output-on-failure
```

Archivos: `inventario.h`, `test_inventario.cpp`, `CMakeLists.txt`.
