# Semana 15, Sesión 2: Qué es el Code Review

> Objetivo de la sesión: realizar una revisión de código entre pares sobre entregas del curso, aplicando criterios explícitos de qué mejora la salud del código.

**Lectura previa de esta sesión:** ["Why Code Reviews Matter"](https://medium.com/airtribe/why-code-reviews-matter-54fb69f8d9cc), Yaniv Bernstein.

**Referencia de esta sesión:** [The Standard of Code Review](https://google.github.io/eng-practices/review/reviewer/standard.html), Google Engineering Practices.

## Antes de empezar

Tu Pull Request del hito del Proyecto Final tiene que estar abierto: en la sesión lo revisa un compañero. En esta carpeta:

- [`criterios_de_revision.md`](./criterios_de_revision.md): qué mirar, en qué orden, y cómo se escribe un comentario. Tenlo abierto durante toda la sesión.
- `pr_ejercicio1/` y `pr_ejercicio2/`: dos Pull Requests de práctica, cada uno con su descripción (`DESCRIPCION_PR.md`), su código, sus pruebas y su `CMakeLists.txt`.

## Respuesta sobre la lectura

Según el artículo, ¿por qué la revisión de código es la forma de que la cultura de ingeniería de un equipo exista de verdad? ¿Qué recomienda hacer con un Pull Request demasiado grande?

_(tu respuesta)_

## Pregunta de apertura

¿Qué significa que un cambio mejore la salud del código? Escribe una señal de que la mejora y una de que la empeora.

_(tu respuesta)_

## Ejercicio 1: el Pull Request #14

Este ejercicio se resuelve en vivo: soy el revisor del Pull Request de Daniela, en `pr_ejercicio1/`. Antes de cada parte, responde:

**Respuesta 1:** lee `DESCRIPCION_PR.md`. Las cuatro pruebas pasan. Antes de leer el código, ¿qué corrías para saber si el cambio está bien?

_(tu respuesta)_

**Respuesta 2:** el compilador da una advertencia sobre `Producto::precio`, y la corrida con `CON_SANITIZERS` falla en dos pruebas que en la compilación normal pasan. ¿Qué crees que reporta cada una?

_(tu respuesta)_

**Respuesta 3:** la prueba `ValorTotal` está en verde. ¿Fallaría si `valorTotal` sumara mal?

_(tu respuesta)_

**Los comentarios que dejé, con su prefijo:**

| Línea | Prefijo | Comentario |
|---|---|---|
| _(…)_ | _(…)_ | _(…)_ |

**La decisión:** _(aprobar o pedir cambios, y por qué)_

## Durante los ConcepTests

**ConcepTest 1. Tu voto, antes de discutir en pareja** (A, B, C o D):

_(tu voto)_

**Tu razonamiento:**

_(tu respuesta)_

**ConcepTest 2. Tu voto, antes de discutir en pareja** (A, B, C o D):

_(tu voto)_

**Tu razonamiento:**

_(tu respuesta)_

## Ejercicio 2: el Pull Request #15

En pareja, 12 minutos. Revisen el Pull Request de Tomás en `pr_ejercicio2/` con los criterios: primero la descripción, después córranlo (también con `-DCON_TSAN=ON`), después el código. Las tres pruebas pasan en la compilación normal.

Escriban sus comentarios aquí, uno por fila, con el número de línea de `cocina.h` o de `test_cocina.cpp`:

| Línea | Prefijo | Comentario: el hecho, por qué importa y qué proponen |
|---|---|---|
| _(…)_ | _(…)_ | _(…)_ |

**La decisión, y cuántos bloqueantes encontraron:**

_(tu respuesta)_

**¿Qué bloqueante no habrían encontrado sin correr ThreadSanitizer? ¿Y cuál no encuentra ThreadSanitizer, y solo se ve leyendo el código?**

_(tu respuesta)_

**Si terminan antes:** llamen a `atenderTurno({{1, 1}, {2, 0}})` desde una prueba nueva. ¿Qué pasa, y qué línea de `atenderTurno` lo causa?

_(tu respuesta)_

## Ejercicio 3: la revisión del hito

Revisas el Pull Request del hito del compañero que te asigne, en GitHub, y él revisa el tuyo. Sigue los criterios en orden.

### Como revisor

1. Clona su fork en una carpeta nueva de tu Codespace, pásate a la rama del Pull Request y corre los comandos de `criterios_de_revision.md`. Anota qué dio cada uno.
2. Revisa el hito contra su lista del enunciado del PSet 4: `Vector2D`, `Grilla<T>`, las dos interfaces, `Entidad`, `Enemigo` y al menos dos enemigos, `Nivel` con sus tres excepciones, el objetivo `pruebas` y al menos 8 pruebas en verde.
3. Deja tus comentarios en las líneas del Pull Request, en GitHub (pestaña **Files changed**), con su prefijo: al menos un **Bien:**, y todos los **Bloqueante:** que encuentres.
4. Termina la revisión con **Approve** o **Request changes**, y un comentario general con la lista de bloqueantes.

**Pega el enlace a tu revisión:**

_(el enlace)_

### Como autor

Para cada comentario que recibiste, cámbialo en tu código o responde en el mismo hilo por qué no. Un bloqueante no se cierra sin una de las dos. Copia la lista en `laboratorios/semana-15-sesion-02/revision_recibida.md` de tu fork:

| Comentario | Prefijo | Qué hiciste |
|---|---|---|
| _(…)_ | _(…)_ | _(…)_ |

**¿Qué comentario que recibiste te habría costado puntos en la entrega final si no lo hubieras recibido?**

_(tu respuesta)_

### Checklist final

- [ ] Corriste el hito de tu compañero, con y sin sanitizers, antes de leerlo.
- [ ] Cada comentario tiene prefijo, línea y un hecho que lo sostiene.
- [ ] Tu revisión termina en Approve o Request changes, con la lista de bloqueantes.
- [ ] Cada bloqueante que recibiste está resuelto o respondido en su hilo.
- [ ] `revision_recibida.md` está en tu fork.

## Antes de la próxima sesión

**Sin lectura nueva.** La próxima sesión es el repaso del examen final, dirigido por sus preguntas. La entrega final del Proyecto Final es un Pull Request antes de esa sesión, y las defensas son en la Semana 16.

¿Qué parte de tu código del Proyecto Final te costaría más explicar en la defensa?

_(tu respuesta)_
