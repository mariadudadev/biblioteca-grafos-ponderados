
#ifndef DIJKSTRA_H
#define DIJKSTRA_H

#include "grafo.h"

int dijkstra_heap(
    const Grafo *grafo,
    int origem,
    double *distancias,
    int *pais,
    double *tempo
);

#endif
