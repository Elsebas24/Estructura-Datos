/*
   buscar.c - Programa de Metodos de Busqueda
   Busqueda Secuencial, Binaria (ordenando con Radix) y Arbol Binario.

   Compilar:
        gcc buscar.c lib/searchlib/search.c lib/simdata/simdata.c lib/mord/mord.c -o buscar -lpthread
   Ejecutar:
        .\buscar.exe    (PowerShell)
        ./buscar        (w64devkit / Linux)
*/

#include<stdio.h>
#include<stdlib.h>
#include "lib/searchlib/search.h"
#include "lib/simdata/simdata.h"

#ifdef _WIN32
#include <windows.h>
#endif


int main(){
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);   // para que los acentos (ó, á) se vean bien en la consola
#endif

    int n = 100000;
    int* arr = simdata(n);
    int clave = 170;

    printf("--- Busqueda secuencial ---\n");
    secuencial(arr, n, clave);

    printf("\n--- Busqueda binaria ---\n");
    binaria(arr, n, clave);

    printf("\n--- Arbol binario ---\n");
    arbol_binario(arr, n, clave);

    free(arr);
    return 0;
}
