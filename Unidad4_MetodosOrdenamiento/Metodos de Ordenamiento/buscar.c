/*
   buscar.c - Programa de Metodos de Busqueda
   Busqueda Secuencial, Bidireccional, Binaria (ordenando con Radix)
   y Arbol Binario, corriendo al mismo tiempo en hilos y midiendo
   el tiempo de cada metodo.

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

    // Los 4 metodos buscan al mismo tiempo, cada uno en su hilo,
    // y se mide cuanto tarda cada uno
    buscar_simultaneo(arr, n, clave);

    free(arr);
    return 0;
}
