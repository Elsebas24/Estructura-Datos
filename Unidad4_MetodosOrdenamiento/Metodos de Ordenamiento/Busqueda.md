# search.h — Librería de Métodos de Búsqueda en C

**Creado por alumnos de la materia de Estructura de Datos — Universidad de Montemorelos**

Librería en C que busca un número (la **clave**) dentro de una colección de enteros con
**3 métodos**:

* Búsqueda secuencial
* Búsqueda binaria (ordena primero una copia con Radix)
* Árbol binario de búsqueda

> La parte de ordenamiento está explicada en [Manual.md](Manual.md).


## Inicio rápido

```
gcc buscar.c lib/searchlib/search.c lib/simdata/simdata.c lib/mord/mord.c -o buscar -lpthread
.\buscar.exe
```

Se compila también `mord.c` porque la búsqueda binaria usa el Radix de esa librería
(y `mord.c` usa hilos, por eso va `-lpthread`).

Ejemplo de salida con 100,000 datos entre 0 y 1000, buscando el `170`:

```
--- Busqueda secuencial ---
El elemento 170 se encuentra en la posición 1011
El elemento 170 se encuentra en la posición 2080
...
El elemento 170 aparece 102 veces en el arreglo.

--- Busqueda binaria ---
El elemento 170 se encuentra en la posición 16990

--- Arbol binario ---
El elemento 170 se encuentra en el árbol (nivel 13) y aparece 102 veces.
```

> La posición de la búsqueda binaria es la del arreglo **ordenado**, por eso no coincide
> con las de la secuencial (que son del arreglo original).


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

### 1. Búsqueda secuencial — `secuencial(arr, n, clave)`

Recorre el arreglo de principio a fin comparando cada dato con la clave.
Imprime **todas** las posiciones donde aparece y cuántas veces está.

* No necesita que el arreglo esté ordenado.
* Complejidad: **O(n)**.

### 2. Búsqueda binaria — `binaria(arr, n, clave)`

Solo funciona con un arreglo **ordenado**, así que primero llama a
`radix_busqueda(arr, n)`, que regresa una **copia ordenada** (el arreglo original no se toca).

Después compara la clave con el dato de en medio:

* Si es igual, lo encontró.
* Si la clave es mayor, sigue buscando en la mitad derecha.
* Si es menor, en la mitad izquierda.

En cada paso descarta la mitad de los datos. Al final libera la copia con `free()`.

* Complejidad de la búsqueda: **O(log n)** (más el ordenamiento, O(d·n) con Radix).

### 3. Árbol binario de búsqueda — `arbol_binario(arr, n, clave)`

1. **Construye el árbol** insertando cada dato del arreglo:
   los menores van a la izquierda y los mayores a la derecha.
   Si un dato se repite no se crea otro nodo, solo sube el contador `veces` del nodo que ya existe.
2. **Busca la clave** bajando desde la raíz: si la clave es menor va a la izquierda,
   si es mayor va a la derecha, hasta encontrarla o llegar a `NULL`.
   Imprime en qué **nivel** del árbol estaba y cuántas veces aparece.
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


## Referencia de funciones

### `lib/searchlib/search.h`

| Función | Descripción | Complejidad |
|---|---|---|
| `secuencial(arr, n, clave)` | Imprime cada posición de la clave y cuántas veces aparece | O(n) |
| `binaria(arr, n, clave)` | Ordena una copia con Radix y busca partiendo a la mitad | O(log n) |
| `arbol_binario(arr, n, clave)` | Construye un árbol binario de búsqueda y busca la clave | O(log n) promedio |

### Funciones de apoyo

| Función | Librería | Descripción |
|---|---|---|
| `simdata(n)` | `simdata.h` | Regresa un arreglo dinámico con `n` enteros aleatorios entre 0 y 1000 |
| `radix_sort(arr, n)` | `mord.h` | Ordena `arr` en su lugar con Radix (solo números no negativos) |
| `radix_busqueda(arr, n)` | `mord.h` | Regresa una **copia ordenada** de `arr` (hay que hacerle `free()`) |

> El arreglo que regresa `simdata` se crea con `malloc`: hay que liberarlo con `free()`.
