# Unidad 4 — Métodos de Ordenamiento y Búsqueda

**Estructura de Datos — Universidad de Montemorelos**

| Tema | Programa | Explicación |
|---|---|---|
| Métodos de ordenamiento | `mo.c` | [Manual.md](Manual.md) |
| Métodos de búsqueda | `buscar.c` | [Busqueda.md](Busqueda.md) |

```
gcc mo.c lib/mord/mord.c lib/simdata/simdata.c -o ordenar -lpthread
.\ordenar.exe

gcc buscar.c lib/searchlib/search.c lib/simdata/simdata.c lib/mord/mord.c -o buscar -lpthread
.\buscar.exe
```
