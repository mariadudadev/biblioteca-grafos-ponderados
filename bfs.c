
#include "bfs.h"

#include <stdlib.h>
#include <time.h>

int bfs(
    const Grafo *grafo,
    int origem,
    int *distancias,
    int *pais,
    double *tempo
) {
    clock_t inicio, fim;
    int *fila;
    int inicio_fila = 0;
    int fim_fila = 0;

    if (tempo != NULL) {
        *tempo = 0.0;
    }

    if (grafo == NULL || grafo->listas == NULL ||
        distancias == NULL || pais == NULL ||
        grafo->num_vertices <= 0 ||
        origem < 0 || origem >= grafo->num_vertices) {
        return 0;
    }

    fila = malloc((size_t)grafo->num_vertices * sizeof(int));

    if (fila == NULL) {
        return 0;
    }

    inicio = clock();

    for (int i = 0; i < grafo->num_vertices; i++) {
        distancias[i] = -1;
        pais[i] = -1;
    }

    distancias[origem] = 0;
    fila[fim_fila++] = origem;

    while (inicio_fila < fim_fila) {
        int atual = fila[inicio_fila++];

        for (size_t i = 0; i < grafo->listas[atual].quantidade; i++) {
            int vizinho = grafo->listas[atual].arestas[i].destino;

            if (distancias[vizinho] == -1) {
                distancias[vizinho] = distancias[atual] + 1;
                pais[vizinho] = atual;

                fila[fim_fila++] = vizinho;
            }
        }
    }

    fim = clock();

    if (tempo != NULL && inicio != (clock_t)-1 && fim != (clock_t)-1) {
        *tempo = (double)(fim - inicio) / CLOCKS_PER_SEC;
    }

    free(fila);

    return 1;
}
