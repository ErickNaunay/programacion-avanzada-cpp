# Semana 15, Sesión 1: Tópicos Avanzados

> Objetivo de la sesión: conectar los temas complementarios del curso entre sí a partir de tus propias preguntas, consolidando una visión integral del lenguaje.

**Sin lectura nueva.** La sesión tiene dos partes: un repaso de la Semana 8 a la Semana 14 dirigido por tus preguntas, y tres temas complementarios cortos que vas a usar en *Invasores*. Esta guía es tu apoyo para llegar con dudas concretas; no se entrega.

## Antes de la sesión

Abre tu `psets/pset-04/` y anota dos dudas de tu propio código del Proyecto Final, cada una ubicada en una fila del mapa. "No me compila la `Grilla`" no es una duda; "no sé si mi `Grilla` debe poder copiarse, o solo moverse" sí.

_(tu primera duda, y su fila del mapa)_

_(tu segunda duda, y su fila del mapa)_

## El mapa de repaso

| Tema | Sesiones | En *Invasores* |
|---|---|---|
| Polimorfismo: `virtual`, `override`, destructor virtual | 8.2 | El ciclo del juego recorre `Enemigo` sin preguntar el tipo |
| Interfaces y clases abstractas | 9.1 | `Dibujable`, `Colisionable`, `Entidad`, `Enemigo` |
| Plantillas | 9.2 | `Grilla<T>` para `char` y para `int` |
| Contenedores e iteradores | 10.1 | Enemigos, proyectiles, el `std::map` de teclas |
| Algoritmos y lambdas | 10.2 | El mejor puntaje, los tiempos por cuadro, una búsqueda |
| Excepciones y `std::optional` | 11.1, 11.2 | `Nivel`, `Arma`, `Marcador`, `ColaDeComandos` |
| GoogleTest, CMake y sanitizers | 12.1, 12.2 | `pruebas`, `CON_SANITIZERS`, `CON_TSAN` |
| Hilos, mutex y atomics | 13.1, 13.2 | El hilo del teclado y la `ColaDeComandos` |
| Rendimiento y memoria contigua | 14.1 | El peor cuadro contra 16,7 ms |

## Autoevaluación

Si no puedes responder una de estas en dos frases, es una buena pregunta para la sesión.

**Polimorfismo e interfaces**
- ¿Qué pasa si `Enemigo` no tiene destructor virtual y `Juego` destruye un `std::unique_ptr<Enemigo>` que apunta a una `Nodriza`?
- ¿Por qué una interfaz sin atributos y solo con funciones virtuales puras no se puede instanciar?

**Plantillas y contenedores**
- ¿Por qué `Grilla<T>` va entera en una cabecera, sin un `.cpp`?
- ¿Qué le pasa a un iterador de un `std::vector` cuando se agrega un elemento y el vector cambia de capacidad?

**Algoritmos, excepciones y `std::optional`**
- ¿Qué devuelve `std::max_element` sobre un vector vacío, y qué tienes que revisar antes de usar el resultado?
- Una operación de `Arma` lanza `std::invalid_argument`: ¿qué tiene que valer la cadencia después?
- ¿Cuándo una función devuelve un `std::optional` y cuándo lanza una excepción?

**Pruebas, CMake y sanitizers**
- ¿Qué prueba de tu hito fallaría si `Grilla<T>::at` no revisara los límites?
- ¿Por qué no se combinan AddressSanitizer y ThreadSanitizer en la misma compilación?

**Concurrencia**
- ¿Qué protege el candado de la `ColaDeComandos`, y qué pasaría sin él?
- ¿Por qué la bandera que detiene al hilo del teclado es un `std::atomic<bool>` y no un `bool`?

## Los tres temas complementarios

Cada uno tiene un programa corto en esta carpeta. Compílalo y córrelo antes o durante la sesión:

```
g++ -std=c++20 -Wall -Wextra demo1_const_referencia.cpp -o demo1 && ./demo1
g++ -std=c++20 -Wall -Wextra demo2_erase_if.cpp -o demo2 && ./demo2
g++ -std=c++20 -Wall -Wextra demo3_mover_no_copiar.cpp -o demo3 && ./demo3
```

### 1. Copiar o mirar: `const` y la referencia constante

`demo1_const_referencia.cpp`. Hasta ahora, cada objeto que pasaste a una función propia se copiaba. `const std::vector<std::string>& nivel` lo pasa sin copiarlo y sin dejar que la función lo cambie; un método `const` promete no cambiar el objeto, y es el único que se puede llamar sobre un objeto constante.

**¿Qué dirección imprime cada versión de la función, comparada con la de `main`? ¿Qué significa?**

_(tu respuesta)_

**Quita el comentario de `marcador.sumar(10);` en `imprimir`. ¿Qué dice el compilador, y por qué?**

_(tu respuesta)_

### 2. Quitar lo destruido: `std::erase_if`

`demo2_erase_if.cpp`. Dos enemigos destruidos, uno al lado del otro.

**¿Cuántos enemigos quedan con el índice y `erase`? ¿Por qué se salvó el de la columna 21?**

_(tu respuesta)_

### 3. Se mueve, no se copia: `= delete` y `= default`

`demo3_mover_no_copiar.cpp`. El enunciado pide que `Nivel` se mueva y no se copie.

**Quita el comentario de `oleadas.push_back(primero);`. ¿Qué error da, y en qué línea de tu código se origina?**

_(tu respuesta)_

**¿Cuántas filas tiene `primero` después de moverlo? ¿Qué te pide el enunciado que quede en el origen de un movimiento de `Grilla<T>`?**

_(tu respuesta)_

## Antes de la próxima sesión

**Lectura:** ["Why Code Reviews Matter"](https://medium.com/airtribe/why-code-reviews-matter-54fb69f8d9cc), Yaniv Bernstein.

El hito del Proyecto Final se entrega como Pull Request antes de la próxima sesión, y en ella revisas el de un compañero. Abre tu Pull Request y léelo como si fuera de otra persona: ¿qué es lo primero que le dirías que cambie?

_(tu respuesta)_
