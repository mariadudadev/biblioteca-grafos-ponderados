
#include "dijkstra.h"
#include "heap.h"

#include <stdlib.h>
#include <math.h>
#include <time.h>

int dijkstra_heap(
    const Grafo *grafo,
    int origem,
    double *distancias,
    int *pais,
    double *tempo
) {
    Heap heap = {0};
    clock_t inicio, fim;

    if (tempo != NULL) {
        *tempo = 0.0;
    }

    if (grafo == NULL || grafo->listas == NULL ||
        distancias == NULL || pais == NULL ||
        grafo->num_vertices <= 0 ||
        origem < 0 || origem >= grafo->num_vertices) {
        return 0;
    }

    if (grafo->possui_peso_negativo) {
        return 0;
    }

    if (!heap_inicializar(&heap, (size_t)grafo->num_vertices)) {
        return 0;
    }

    inicio = clock();

    for (int i = 0; i < grafo->num_vertices; i++) {
        distancias[i] = INFINITY;
        pais[i] = -1;
    }

    distancias[origem] = 0.0;
    heap_inserir(&heap, origem, 0.0);

    while (!heap_vazio(&heap)) {
        int atual;
        double distancia_atual;

        if (!heap_extrair_minimo(&heap, &atual, &distancia_atual)) {
            break;
        }

        for (size_t i = 0; i < grafo->listas[atual].quantidade; i++) {
            Aresta aresta = grafo->listas[atual].arestas[i];

            int vizinho = aresta.destino;
            double nova_distancia = distancia_atual + aresta.peso;

            if (nova_distancia < distancias[vizinho]) {
                distancias[vizinho] = nova_distancia;
                pais[vizinho] = atual;

                heap_inserir(&heap, vizinho, nova_distancia);
            }
        }
    }

    fim = clock();

    if (tempo != NULL && inicio != (clock_t)-1 && fim != (clock_t)-1) {
        *tempo = (double)(fim - inicio) / CLOCKS_PER_SEC;
    }

    heap_liberar(&heap);

    return 1;
}
