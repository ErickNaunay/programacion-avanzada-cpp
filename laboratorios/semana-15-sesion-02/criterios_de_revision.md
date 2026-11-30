# Criterios de revisión

Un cambio se aprueba cuando deja el código mejor de lo que estaba, aunque no sea perfecto. Estos criterios dicen qué mirar y en qué orden; los comentarios se apoyan en hechos (lo que imprime el compilador, lo que reporta un sanitizer, una prueba que falla), no en gustos.

## El orden

1. **La descripción.** ¿Qué dice que hace el cambio? Todo lo demás se revisa contra eso.
2. **Correrlo.** Antes de leer una línea:
   ```
   cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug && cmake --build build
   ctest --test-dir build --output-on-failure
   cmake -S . -B build-asan -DCMAKE_BUILD_TYPE=Debug -DCON_SANITIZERS=ON && cmake --build build-asan
   ctest --test-dir build-asan --output-on-failure
   ```
   Y con `-DCON_TSAN=ON` si el cambio tiene hilos. Una advertencia del compilador, una prueba en rojo o un reporte de un sanitizer ya son un comentario.
3. **Lo central primero.** La clase o la función que el cambio agrega; después, lo que la usa; al final, las pruebas.

## Qué mirar

| Tema | Preguntas |
|---|---|
| Diseño | ¿Cada clase tiene una responsabilidad? ¿El código recorre las entidades por su base, sin preguntar el tipo? ¿Agregar una variante obliga a cambiar código que ya funcionaba? |
| Corrección | ¿Cada operación valida antes de cambiar el objeto? ¿Qué pasa con la lista vacía, el primer y el último elemento, el valor en el borde? ¿Una búsqueda sin resultado devuelve un `std::optional` vacío, o un -1? |
| Memoria y propiedad | ¿Quién es dueño de cada objeto? ¿Hay un `new` sin su `delete`, o una clase con un puntero crudo sin destructor, sin movimiento o con copia por defecto? ¿La base tiene destructor virtual? ¿Cada derivada usa `override`? |
| Errores | ¿Las excepciones tienen el tipo y el mensaje que se piden? ¿Se atrapan por referencia constante? ¿Alguna se atrapa y se descarta en silencio? |
| Concurrencia | ¿Qué protege cada candado? ¿Se lee y se escribe lo mismo desde dos hilos sin candado ni `atomic`? ¿Revisar y actuar están en la misma sección crítica? ¿Cada hilo tiene su `join()` en todos los caminos, también si algo lanza? |
| Pruebas | ¿Cada prueba fallaría si el código estuviera mal? ¿Están los casos borde? ¿El nombre dice qué comportamiento comprueba? |
| Lectura | ¿Los nombres dicen qué es cada cosa? ¿Hay números sueltos que merecen una constante con nombre? ¿Un ciclo escrito a mano donde iba un algoritmo? ¿Se copia un contenedor que solo se mira? |

## Cómo se escribe un comentario

Cada comentario va en la línea a la que se refiere, empieza con un prefijo y dice el hecho, por qué importa y qué propone.

| Prefijo | Qué significa |
|---|---|
| **Bloqueante:** | No apruebo hasta que se resuelva: un error, una fuga, un data race, una regla del enunciado que no se cumple |
| **Nit:** | Mejora menor y opcional: un nombre, una constante, un estilo. El autor decide |
| **Pregunta:** | No entiendo algo, o no sé si es un error. Pido que me lo explique |
| **Bien:** | Algo que está bien hecho y que vale la pena decir |

Un comentario es sobre el código, no sobre la persona: "esta función no libera `datos`" y no "olvidaste liberar". Al final, la decisión: aprobar, o pedir cambios con la lista de los bloqueantes.
