#include "search.h"
#include "../mord/mord.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>


/* Tiempo actual en segundos (reloj real, sirve con hilos) */
static double reloj(){
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return t.tv_sec + t.tv_nsec / 1000000000.0;
}

static void limpiar(Resultado *r){
    r->encontrado = 0;
    r->posicion = -1;
    r->veces = 0;
    r->nivel = 0;
    r->comparaciones = 0;
    r->preparacion = 0.0;
}


/* ---------------- Busqueda secuencial ----------------
   Recorre todo el arreglo de principio a fin.
   Guarda la primera posicion y cuenta todas las veces que aparece. */

void secuencial(int *arr, int n, int clave, Resultado *r){
    limpiar(r);
    for (int i = 0; i < n; i++) {
        r->comparaciones++;
        if (arr[i] == clave) {
            if (r->veces == 0) {
                r->posicion = i;
            }
            r->veces++;
        }
    }
    r->encontrado = (r->veces > 0);
}


/* ---------------- Busqueda secuencial bidireccional ----------------
   Busca desde los dos extremos a la vez: "izq" avanza desde el inicio
   y "der" retrocede desde el final, hasta que se encuentran a la mitad.
   Se detiene en cuanto encuentra la clave por cualquiera de los dos lados,
   asi que si la clave esta cerca del final la encuentra mucho antes que
   la secuencial normal. No necesita que el arreglo este ordenado. */

void bidireccional(int *arr, int n, int clave, Resultado *r){
    int izq = 0;
    int der = n - 1;

    limpiar(r);
    while (izq <= der) {
        r->comparaciones++;
        if (arr[izq] == clave) {
            r->posicion = izq;
            break;
        }

        r->comparaciones++;
        if (arr[der] == clave) {
            r->posicion = der;
            break;
        }

        izq++;
        der--;
    }

    if (r->posicion != -1) {
        r->encontrado = 1;
        r->veces = 1;   // se detiene en la primera que encuentra
    }
}


/* ---------------- Busqueda binaria ----------------
   Ordena una copia con Radix y busca partiendo a la mitad. */

void binaria(int *arr, int n, int clave, Resultado *r){
    int mitad;
    int inicio = 0;
    int fin = n - 1;

    limpiar(r);

    double t0 = reloj();
    int *arreglo_ordenado = radix_busqueda(arr, n);
    r->preparacion = reloj() - t0;

    if (arreglo_ordenado == NULL) {
        return;
    }

    while (inicio <= fin) {
        mitad = inicio + (fin - inicio) / 2;

        r->comparaciones++;
        if (arreglo_ordenado[mitad] == clave) {
            r->encontrado = 1;
            r->posicion = mitad;
            r->veces = 1;
            break;
        }

        if (arreglo_ordenado[mitad] < clave) {
            inicio = mitad + 1;
        } else {
            fin = mitad - 1;
        }
    }
    free(arreglo_ordenado);
}


/* ---------------- Arbol binario de busqueda ----------------
   1) Se construye el arbol con los datos: menores a la izquierda,
      mayores a la derecha. Los repetidos no crean nodo nuevo,
      solo suben el contador "veces" del nodo que ya existe.
   2) Se busca la clave bajando por el arbol desde la raiz.
   3) Se libera la memoria del arbol. */

typedef struct Nodo {
    int dato;
    int veces;              // cuantas veces aparece el dato en el arreglo
    struct Nodo *izq;
    struct Nodo *der;
} Nodo;

static Nodo* crear_nodo(int dato){
    Nodo *nuevo = (Nodo *)malloc(sizeof(Nodo));
    if (nuevo == NULL) {
        return NULL;
    }
    nuevo->dato = dato;
    nuevo->veces = 1;
    nuevo->izq = NULL;
    nuevo->der = NULL;
    return nuevo;
}

static Nodo* insertar(Nodo *raiz, int dato){
    if (raiz == NULL) {
        return crear_nodo(dato);
    }

    if (dato < raiz->dato) {
        raiz->izq = insertar(raiz->izq, dato);
    } else if (dato > raiz->dato) {
        raiz->der = insertar(raiz->der, dato);
    } else {
        raiz->veces++;      // dato repetido
    }
    return raiz;
}

static void liberar_arbol(Nodo *raiz){
    if (raiz == NULL) {
        return;
    }
    liberar_arbol(raiz->izq);
    liberar_arbol(raiz->der);
    free(raiz);
}

void arbol_binario(int *arr, int n, int clave, Resultado *r){
    Nodo *raiz = NULL;

    limpiar(r);

    // 1) Construir el arbol con los datos del arreglo
    double t0 = reloj();
    for (int i = 0; i < n; i++) {
        raiz = insertar(raiz, arr[i]);
    }
    r->preparacion = reloj() - t0;

    // 2) Buscar la clave
    Nodo *actual = raiz;
    int niveles = 0;
    while (actual != NULL) {
        niveles++;
        r->comparaciones++;
        if (clave == actual->dato) {
            r->encontrado = 1;
            r->nivel = niveles;
            r->veces = actual->veces;
            break;
        }

        if (clave < actual->dato) {
            actual = actual->izq;
        } else {
            actual = actual->der;
        }
    }

    // 3) Liberar la memoria
    liberar_arbol(raiz);
}


/* =================== BUSQUEDA SIMULTANEA (HILOS) =================== */

/* Informacion que recibe cada hilo */
typedef struct {
    char nombre[20];
    void (*metodo)(int *, int, int, Resultado *);
    int *datos;          // todos leen el mismo arreglo (solo lectura)
    int n;
    int clave;
    Resultado res;
    double segundos;     // tiempo total del metodo (preparacion + busqueda)
} TareaBusqueda;


/* Funcion que ejecuta cada hilo */
static void *hilo_buscar(void *arg){
    TareaBusqueda *t = (TareaBusqueda *) arg;
    double inicio = reloj();

    t->metodo(t->datos, t->n, t->clave, &t->res);

    t->segundos = reloj() - inicio;
    return NULL;
}


/*
   Busca la misma clave con los 4 metodos al mismo tiempo
   (un hilo por metodo) y al final muestra la tabla de resultados
   y tiempos. El arreglo no se modifica: ningun metodo escribe en el,
   por eso los hilos pueden compartirlo sin copiarlo.
*/
void buscar_simultaneo(int *arr, int n, int clave){
    enum { METODOS = 4 };
    pthread_t hilos[METODOS];
    TareaBusqueda tareas[METODOS] = {
        { "Secuencial",    secuencial    },
        { "Bidireccional", bidireccional },
        { "Binaria",       binaria       },
        { "Arbol binario", arbol_binario }
    };

    for (int i = 0; i < METODOS; i++) {
        tareas[i].datos = arr;
        tareas[i].n = n;
        tareas[i].clave = clave;
    }

    printf("Buscando el %d en %d datos de manera simultanea...\n\n", clave, n);

    for (int i = 0; i < METODOS; i++) {
        pthread_create(&hilos[i], NULL, hilo_buscar, &tareas[i]);
    }
    for (int i = 0; i < METODOS; i++) {
        pthread_join(hilos[i], NULL);
    }

    printf("%-14s %-11s %-9s %-7s %-14s %-16s %s\n",
           "Metodo", "Encontrado", "Posicion", "Veces", "Comparaciones",
           "Preparacion (s)", "Tiempo total (s)");
    printf("--------------------------------------------------------------------------------------------\n");

    for (int i = 0; i < METODOS; i++) {
        Resultado *r = &tareas[i].res;
        char pos[16];

        if (!r->encontrado) {
            snprintf(pos, sizeof pos, "-");
        } else if (r->nivel > 0) {
            snprintf(pos, sizeof pos, "nivel %d", r->nivel);
        } else {
            snprintf(pos, sizeof pos, "%d", r->posicion);
        }

        printf("%-14s %-11s %-9s %-7d %-14ld %-16.6f %.6f\n",
               tareas[i].nombre,
               r->encontrado ? "Si" : "No",
               pos,
               r->veces,
               r->comparaciones,
               r->preparacion,
               tareas[i].segundos);
    }

    printf("\n* Posicion de la binaria = posicion en el arreglo ORDENADO.\n");
    printf("* Bidireccional y binaria se detienen en la primera coincidencia (Veces = 1).\n");
    printf("* Preparacion = ordenar con Radix (binaria) o construir el arbol.\n");
}
