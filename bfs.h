
#ifndef BFS_H
#define BFS_H

#include "grafo.h"

int bfs(
    const Grafo *grafo,
    int origem,
    int *distancias,
    int *pais,
    double *tempo
);

#endif
