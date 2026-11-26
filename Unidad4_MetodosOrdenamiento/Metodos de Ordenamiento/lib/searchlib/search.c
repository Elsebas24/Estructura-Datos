#include "search.h"
#include "../mord/mord.h"
#include <stdio.h>
#include <stdlib.h>


void secuencial(int* arr, int n, int clave){
    int count=0;
    for(int i = 0; i < n; i++){
        if(arr[i] == clave){
            count++;
            printf("El elemento %d se encuentra en la posición %d\n", clave, i);
        }
    }
    printf("El elemento %d aparece %d veces en el arreglo.\n", clave, count);
}

void binaria(int* arr, int n, int clave){
    int mitad = n / 2;
    int inicio = 0;
    int fin = n - 1;
    int *arreglo_ordenado = radix_busqueda(arr, n);
    if (arreglo_ordenado == NULL) {
        printf("No se pudo ordenar el arreglo para la búsqueda binaria.\n");
        return;
    }

    while (inicio <= fin) {
        mitad = inicio + (fin - inicio) / 2;

        if (arreglo_ordenado[mitad] == clave) {
            printf("El elemento %d se encuentra en la posición %d\n", clave, mitad);
            free(arreglo_ordenado);
            return;
        }

        if (arreglo_ordenado[mitad] < clave) {
            inicio = mitad + 1;
        } else {
            fin = mitad - 1;
        }
    }
    printf("El elemento %d no se encuentra en el arreglo.\n", clave);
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

void arbol_binario(int* arr, int n, int clave){
    Nodo *raiz = NULL;

    // 1) Construir el arbol con los datos del arreglo
    for (int i = 0; i < n; i++) {
        raiz = insertar(raiz, arr[i]);
    }

    // 2) Buscar la clave
    Nodo *actual = raiz;
    int niveles = 0;
    while (actual != NULL) {
        niveles++;
        if (clave == actual->dato) {
            printf("El elemento %d se encuentra en el árbol (nivel %d) y aparece %d veces.\n",
                   clave, niveles, actual->veces);
            liberar_arbol(raiz);
            return;
        }

        if (clave < actual->dato) {
            actual = actual->izq;
        } else {
            actual = actual->der;
        }
    }

    printf("El elemento %d no se encuentra en el árbol.\n", clave);

    // 3) Liberar la memoria
    liberar_arbol(raiz);
}
