
#include "bellman_ford.h"

#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
#include <time.h>

static void liberar_inverso(ListaAdjacencia *inverso, int n) {
    if (inverso == NULL) {
        return;
    }

    for (int i = 0; i < n; i++) {
        free(inverso[i].arestas);
    }

    free(inverso);
}

static int montar_grafo_inverso(
    const Grafo *grafo,
    ListaAdjacencia **resultado
) {
    int n = grafo->num_vertices;

    size_t *graus = calloc((size_t)n, sizeof(size_t));
    size_t *cursor = calloc((size_t)n, sizeof(size_t));
    ListaAdjacencia *inverso = NULL;

    if (graus == NULL || cursor == NULL) {
        free(graus);
        free(cursor);
        return 0;
    }

    for (int v = 0; v < n; v++) {
        for (size_t i = 0; i < grafo->listas[v].quantidade; i++) {
            int destino = grafo->listas[v].arestas[i].destino;

            if (destino < 0 || destino >= n || graus[destino] == SIZE_MAX) {
                free(graus);
                free(cursor);
                return 0;
            }

            graus[destino]++;
        }
    }

    inverso = calloc((size_t)n, sizeof(ListaAdjacencia));

    if (inverso == NULL) {
        free(graus);
        free(cursor);
        return 0;
    }

    for (int v = 0; v < n; v++) {
        if (graus[v] > 0) {
            if (graus[v] > SIZE_MAX / sizeof(Aresta)) {
                liberar_inverso(inverso, n);
                free(graus);
                free(cursor);
                return 0;
            }

            inverso[v].arestas = malloc(graus[v] * sizeof(Aresta));

            if (inverso[v].arestas == NULL) {
                liberar_inverso(inverso, n);
                free(graus);
                free(cursor);
                return 0;
            }
        }

        inverso[v].quantidade = graus[v];
    }

    for (int v = 0; v < n; v++) {
        for (size_t i = 0; i < grafo->listas[v].quantidade; i++) {
            Aresta aresta = grafo->listas[v].arestas[i];
            int destino = aresta.destino;

            inverso[destino].arestas[cursor[destino]].destino = v;
            inverso[destino].arestas[cursor[destino]].peso = aresta.peso;

            cursor[destino]++;
        }
    }

    free(graus);
    free(cursor);

    *resultado = inverso;

    return 1;
}

int bellman_ford_destino(
    const Grafo *grafo,
    int destino,
    double *distancias,
    int *proximos,
    int *ciclo_negativo,
    double *tempo
) {
    int n;
    double *anterior = NULL;
    double *atual = NULL;
    int *ativos = NULL;
    int *novos = NULL;
    unsigned char *marcados = NULL;
    ListaAdjacencia *inverso = NULL;

    int quantidade_ativos = 0;
    clock_t inicio, fim;

    if (tempo != NULL) {
        *tempo = 0.0;
    }

    if (ciclo_negativo != NULL) {
        *ciclo_negativo = 0;
    }

    if (grafo == NULL || grafo->listas == NULL ||
        distancias == NULL || proximos == NULL ||
        ciclo_negativo == NULL ||
        grafo->num_vertices <= 0 ||
        destino < 0 || destino >= grafo->num_vertices) {
        return 0;
    }

    n = grafo->num_vertices;

    if ((size_t)n > SIZE_MAX / sizeof(double) ||
        (size_t)n > SIZE_MAX / sizeof(int)) {
        return 0;
    }

    anterior = malloc((size_t)n * sizeof(double));
    atual = malloc((size_t)n * sizeof(double));
    ativos = malloc((size_t)n * sizeof(int));
    novos = malloc((size_t)n * sizeof(int));
    marcados = calloc((size_t)n, sizeof(unsigned char));

    if (anterior == NULL || atual == NULL ||
        ativos == NULL || novos == NULL || marcados == NULL) {
        goto erro;
    }

    inicio = clock();

    if (!montar_grafo_inverso(grafo, &inverso)) {
        goto erro;
    }

    for (int i = 0; i < n; i++) {
        anterior[i] = INFINITY;
        proximos[i] = -1;
    }

    anterior[destino] = 0.0;

    ativos[quantidade_ativos++] = destino;

    for (int iteracao = 1; iteracao < n; iteracao++) {
        int quantidade_novos = 0;

        memcpy(atual, anterior, (size_t)n * sizeof(double));
        memset(marcados, 0, (size_t)n * sizeof(unsigned char));

        for (int i = 0; i < quantidade_ativos; i++) {
            int w = ativos[i];

            if (!isfinite(anterior[w])) {
                continue;
            }

            for (size_t j = 0; j < inverso[w].quantidade; j++) {
                Aresta aresta = inverso[w].arestas[j];
                int v = aresta.destino;

                double candidato = aresta.peso + anterior[w];

                if (candidato < atual[v]) {
                    atual[v] = candidato;
                    proximos[v] = w;

                    if (!marcados[v]) {
                        novos[quantidade_novos++] = v;
                        marcados[v] = 1;
                    }
                }
            }
        }

        double *temporario = anterior;
        anterior = atual;
        atual = temporario;

        int *temporario_ativos = ativos;
        ativos = novos;
        novos = temporario_ativos;

        quantidade_ativos = quantidade_novos;

        if (quantidade_ativos == 0) {
            break;
        }
    }

    /*
       Detecta ciclos negativos e identifica os vertices
       que ainda podem ter suas distancias reduzidas.
    */

    memset(marcados, 0, (size_t)n * sizeof(unsigned char));

    quantidade_ativos = 0;

    for (int v = 0; v < n; v++) {
        for (size_t i = 0; i < grafo->listas[v].quantidade; i++) {
            Aresta aresta = grafo->listas[v].arestas[i];
            int w = aresta.destino;

            if (isfinite(anterior[w]) &&
                anterior[v] > aresta.peso + anterior[w]) {

                *ciclo_negativo = 1;

                if (!marcados[v]) {
                    ativos[quantidade_ativos++] = v;
                    marcados[v] = 1;
                }
            }
        }
    }

    /*
       Propaga a identificacao dos vertices afetados
       pelo ciclo negativo usando o grafo inverso.
    */

    for (int inicio_fila = 0;
         inicio_fila < quantidade_ativos;
         inicio_fila++) {

        int atual_vertice = ativos[inicio_fila];

        for (size_t i = 0;
             i < inverso[atual_vertice].quantidade;
             i++) {

            int vizinho = inverso[atual_vertice].arestas[i].destino;

            if (!marcados[vizinho]) {
                marcados[vizinho] = 1;
                ativos[quantidade_ativos++] = vizinho;
            }
        }
    }

    memcpy(distancias, anterior, (size_t)n * sizeof(double));

    for (int v = 0; v < n; v++) {
        if (marcados[v]) {
            distancias[v] = -INFINITY;
            proximos[v] = -1;
        }
    }

    fim = clock();

    if (tempo != NULL && inicio != (clock_t)-1 && fim != (clock_t)-1) {
        *tempo = (double)(fim - inicio) / CLOCKS_PER_SEC;
    }

    liberar_inverso(inverso, n);
    free(anterior);
    free(atual);
    free(ativos);
    free(novos);
    free(marcados);

    return 1;

erro:
    liberar_inverso(inverso, n);
    free(anterior);
    free(atual);
    free(ativos);
    free(novos);
    free(marcados);

    return 0;
}
