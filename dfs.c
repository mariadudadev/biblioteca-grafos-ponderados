
#include "dfs.h"

#include <stdlib.h>
#include <time.h>

typedef struct {
    int vertice;
    size_t proxima_aresta;
} QuadroDFS;

int dfs(
    const Grafo *grafo,
    int origem,
    int *profundidades,
    int *pais,
    double *tempo
) {
    clock_t inicio, fim;
    QuadroDFS *pilha;
    int topo = 0;

    if (tempo != NULL) {
        *tempo = 0.0;
    }

    if (grafo == NULL || grafo->listas == NULL ||
        profundidades == NULL || pais == NULL ||
        grafo->num_vertices <= 0 ||
        origem < 0 || origem >= grafo->num_vertices) {
        return 0;
    }

    pilha = malloc((size_t)grafo->num_vertices * sizeof(QuadroDFS));

    if (pilha == NULL) {
        return 0;
    }

    inicio = clock();

    for (int i = 0; i < grafo->num_vertices; i++) {
        profundidades[i] = -1;
        pais[i] = -1;
    }

    profundidades[origem] = 0;

    pilha[topo].vertice = origem;
    pilha[topo].proxima_aresta = 0;

    while (1) {
        int atual = pilha[topo].vertice;
        size_t quantidade = grafo->listas[atual].quantidade;

        if (pilha[topo].proxima_aresta < quantidade) {
            int vizinho = grafo->listas[atual]
                .arestas[pilha[topo].proxima_aresta].destino;

            pilha[topo].proxima_aresta++;

            if (profundidades[vizinho] == -1) {
                profundidades[vizinho] = profundidades[atual] + 1;
                pais[vizinho] = atual;

                topo++;

                pilha[topo].vertice = vizinho;
                pilha[topo].proxima_aresta = 0;
            }
        } else {
            if (topo == 0) {
                break;
            }

            topo--;
        }
    }

    fim = clock();

    if (tempo != NULL && inicio != (clock_t)-1 && fim != (clock_t)-1) {
        *tempo = (double)(fim - inicio) / CLOCKS_PER_SEC;
    }

    free(pilha);

    return 1;
}
