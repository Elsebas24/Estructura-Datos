#ifndef SEARCH_H
#define SEARCH_H

/*
   search.h - Libreria de Metodos de Busqueda

   Cada metodo NO imprime nada: guarda lo que encontro en un Resultado.
   Asi se pueden correr todos al mismo tiempo (un hilo por metodo)
   sin que sus printf se mezclen en la consola.
*/

typedef struct {
    int encontrado;      /* 1 si la clave esta, 0 si no */
    int posicion;        /* posicion donde la encontro (-1 si no esta) */
    int veces;           /* cuantas veces aparece (secuencial y arbol) */
    int nivel;           /* nivel del arbol donde estaba (solo arbol) */
    long comparaciones;  /* comparaciones contra la clave */
    double preparacion;  /* segundos en ordenar (binaria) o construir el arbol */
} Resultado;


/* ---------- Metodos de busqueda ---------- */

void secuencial(int *arr, int n, int clave, Resultado *r);
void bidireccional(int *arr, int n, int clave, Resultado *r);
void binaria(int *arr, int n, int clave, Resultado *r);
void arbol_binario(int *arr, int n, int clave, Resultado *r);


/* ---------- Los 4 metodos al mismo tiempo (hilos) ---------- */

void buscar_simultaneo(int *arr, int n, int clave);

#endif // SEARCH_H
