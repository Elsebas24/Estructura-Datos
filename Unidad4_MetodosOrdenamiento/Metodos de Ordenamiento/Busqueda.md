# search.h — Librería de Métodos de Búsqueda en C

**Creado por alumnos de la materia de Estructura de Datos — Universidad de Montemorelos**

Librería en C que busca un número (la **clave**) dentro de una colección de enteros con
**4 métodos que corren al mismo tiempo, cada uno en su propio hilo**, y mide cuánto
tarda cada uno:

* Búsqueda secuencial
* Búsqueda secuencial bidireccional
* Búsqueda binaria (ordena primero una copia con Radix)
* Árbol binario de búsqueda

> La parte de ordenamiento está explicada en [Manual.md](Manual.md).


## Inicio rápido

```
gcc buscar.c lib/searchlib/search.c lib/simdata/simdata.c lib/mord/mord.c -o buscar -lpthread
.\buscar.exe
```

Se compila también `mord.c` porque la búsqueda binaria usa el Radix de esa librería.
`-lpthread` es por los hilos (`search.c` lanza un hilo por método).

Ejemplo de salida con 100,000 datos entre 0 y 1000, buscando el `170`:

```
Buscando el 170 en 100000 datos de manera simultanea...

Metodo         Encontrado  Posicion  Veces   Comparaciones  Preparacion (s)  Tiempo total (s)
--------------------------------------------------------------------------------------------
Secuencial     Si          143       101     100000         0.000000         0.000508
Bidireccional  Si          143       1       287            0.000000         0.000003
Binaria        Si          17088     1       10             0.011805         0.011809
Arbol binario  Si          nivel 11  101     11             0.022149         0.022234
```

* **Comparaciones**: cuántas veces se comparó un dato con la clave.
* **Preparación**: tiempo en ordenar la copia (binaria) o construir el árbol.
* **Tiempo total**: preparación + búsqueda, medido dentro del hilo de cada método.

> La posición de la búsqueda binaria es la del arreglo **ordenado**, por eso no coincide
> con la de la secuencial (que es del arreglo original).
>
> Los tiempos cambian en cada ejecución porque los datos son aleatorios.

Fíjate que la binaria y el árbol hacen muy pocas comparaciones, pero tardan más en total:
casi todo su tiempo se va en **preparar** los datos (ordenar / construir el árbol).
Convienen cuando se van a hacer muchas búsquedas sobre los mismos datos.


## Estructura

```
├── buscar.c             Programa principal de búsqueda
├── lib/
│   ├── searchlib/       Métodos de búsqueda
│   │   ├── search.h
│   │   └── search.c
│   ├── mord/            radix_busqueda() para ordenar antes de la binaria
│   └── simdata/         simdata(n) para generar los datos
```


## Cómo funciona cada método

Ningún método imprime: cada uno guarda lo que encontró en un `Resultado`
(así los `printf` de los hilos no se revuelven en la consola).

```c
typedef struct {
    int encontrado;      // 1 si la clave está, 0 si no
    int posicion;        // dónde la encontró (-1 si no está)
    int veces;           // cuántas veces aparece
    int nivel;           // nivel del árbol (solo árbol)
    long comparaciones;  // comparaciones contra la clave
    double preparacion;  // segundos en ordenar o construir el árbol
} Resultado;
```

### 1. Búsqueda secuencial — `secuencial(arr, n, clave, &r)`

Recorre el arreglo de principio a fin comparando cada dato con la clave.
Guarda la **primera** posición y cuenta **cuántas veces** aparece
(por eso siempre hace `n` comparaciones).

* No necesita que el arreglo esté ordenado.
* Complejidad: **O(n)**.

### 2. Búsqueda secuencial bidireccional — `bidireccional(arr, n, clave, &r)`

Busca desde **los dos extremos a la vez**: `izq` avanza desde el inicio y `der` retrocede
desde el final, hasta que se cruzan a la mitad. Se detiene en cuanto encuentra la clave
por cualquiera de los dos lados.

```c
while (izq <= der) {
    if (arr[izq] == clave) -> encontrada en izq
    if (arr[der] == clave) -> encontrada en der
    izq++;  der--;
}
```

* No necesita que el arreglo esté ordenado.
* Si la clave está cerca del final, la encuentra mucho antes que la secuencial normal.
* Complejidad: **O(n)** (en el peor caso, n/2 vueltas con 2 comparaciones cada una).

### 3. Búsqueda binaria — `binaria(arr, n, clave, &r)`

Solo funciona con un arreglo **ordenado**, así que primero llama a
`radix_busqueda(arr, n)`, que regresa una **copia ordenada** (el arreglo original no se toca).

Después compara la clave con el dato de en medio:

* Si es igual, lo encontró.
* Si la clave es mayor, sigue buscando en la mitad derecha.
* Si es menor, en la mitad izquierda.

En cada paso descarta la mitad de los datos. Al final libera la copia con `free()`.

* Complejidad de la búsqueda: **O(log n)** (más el ordenamiento, O(d·n) con Radix).

### 4. Árbol binario de búsqueda — `arbol_binario(arr, n, clave, &r)`

1. **Construye el árbol** insertando cada dato del arreglo:
   los menores van a la izquierda y los mayores a la derecha.
   Si un dato se repite no se crea otro nodo, solo sube el contador `veces` del nodo que ya existe.
2. **Busca la clave** bajando desde la raíz: si la clave es menor va a la izquierda,
   si es mayor va a la derecha, hasta encontrarla o llegar a `NULL`.
   Guarda en qué **nivel** del árbol estaba y cuántas veces aparece.
3. **Libera** todos los nodos del árbol.

```c
typedef struct Nodo {
    int dato;
    int veces;            // cuántas veces aparece el dato
    struct Nodo *izq;
    struct Nodo *der;
} Nodo;
```

* Complejidad de la búsqueda: **O(log n)** en promedio, **O(n)** en el peor caso
  (si los datos se insertan ya ordenados, el árbol queda como una lista).

### Búsqueda simultánea con hilos — `buscar_simultaneo(arr, n, clave)`

Igual que `ordenar_simultaneo` en la librería de ordenamiento:

1. Crea un hilo (`pthread_create`) por cada método.
2. Dentro de cada hilo toma el tiempo antes y después de buscar
   (`clock_gettime(CLOCK_MONOTONIC)`, reloj real que sirve con hilos).
3. Espera a que todos terminen (`pthread_join`) e imprime la tabla.

Los 4 hilos leen **el mismo arreglo** sin copiarlo, porque ninguno lo modifica
(la binaria ordena su propia copia).


## Referencia de funciones

### `lib/searchlib/search.h`

| Función | Descripción | Complejidad |
|---|---|---|
| `secuencial(arr, n, clave, &r)` | Primera posición y cuántas veces aparece la clave | O(n) |
| `bidireccional(arr, n, clave, &r)` | Busca desde los dos extremos hasta encontrarla | O(n) |
| `binaria(arr, n, clave, &r)` | Ordena una copia con Radix y busca partiendo a la mitad | O(log n) |
| `arbol_binario(arr, n, clave, &r)` | Construye un árbol binario de búsqueda y busca la clave | O(log n) promedio |
| `buscar_simultaneo(arr, n, clave)` | Corre los 4 métodos en hilos y muestra la tabla de tiempos | — |

### Funciones de apoyo

| Función | Librería | Descripción |
|---|---|---|
| `simdata(n)` | `simdata.h` | Regresa un arreglo dinámico con `n` enteros aleatorios entre 0 y 1000 |
| `radix_sort(arr, n)` | `mord.h` | Ordena `arr` en su lugar con Radix (solo números no negativos) |
| `radix_busqueda(arr, n)` | `mord.h` | Regresa una **copia ordenada** de `arr` (hay que hacerle `free()`) |

> El arreglo que regresa `simdata` se crea con `malloc`: hay que liberarlo con `free()`.
