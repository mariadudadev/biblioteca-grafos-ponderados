
#ifndef DFS_H
#define DFS_H

#include "grafo.h"

int dfs(
    const Grafo *grafo,
    int origem,
    int *profundidades,
    int *pais,
    double *tempo
);

#endif
