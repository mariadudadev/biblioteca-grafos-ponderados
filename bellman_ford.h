
#ifndef BELLMAN_FORD_H
#define BELLMAN_FORD_H

#include "grafo.h"

int bellman_ford_destino(
    const Grafo *grafo,
    int destino,
    double *distancias,
    int *proximos,
    int *ciclo_negativo,
    double *tempo
);

#endif
