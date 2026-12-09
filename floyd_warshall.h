
#ifndef FLOYD_WARSHALL_H
#define FLOYD_WARSHALL_H

#include "grafo.h"

int floyd_warshall(
    const Grafo *grafo,
    double *distancias,
    int *pais,
    int *ciclo_negativo,
    double *tempo
);

#endif
