
#include "floyd_warshall.h"

#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include <time.h>

int floyd_warshall(
    const Grafo *grafo,
    double *distancias,
    int *pais,
    int *ciclo_negativo,
    double *tempo
) {
    int n;
    size_t total;
    unsigned char *ciclos = NULL;
    clock_t inicio, fim;

    if (tempo != NULL) {
        *tempo = 0.0;
    }

    if (ciclo_negativo != NULL) {
        *ciclo_negativo = 0;
    }

    if (grafo == NULL || grafo->listas == NULL ||
        distancias == NULL || pais == NULL ||
        ciclo_negativo == NULL ||
        grafo->num_vertices <= 0) {
        return 0;
    }

    n = grafo->num_vertices;

    if ((size_t)n > SIZE_MAX / (size_t)n) {
        return 0;
    }

    total = (size_t)n * (size_t)n;

    if (total > SIZE_MAX / sizeof(double) ||
        total > SIZE_MAX / sizeof(int)) {
        return 0;
    }

    for (int v = 0; v < n; v++) {
        if (grafo->listas[v].quantidade > 0 &&
            grafo->listas[v].arestas == NULL) {
            return 0;
        }

        for (size_t i = 0; i < grafo->listas[v].quantidade; i++) {
            Aresta aresta = grafo->listas[v].arestas[i];

            if (aresta.destino < 0 || aresta.destino >= n ||
                !isfinite(aresta.peso)) {
                return 0;
            }
        }
    }

    ciclos = calloc((size_t)n, sizeof(unsigned char));

    if (ciclos == NULL) {
        return 0;
    }

    inicio = clock();

    for (int i = 0; i < n; i++) {
        double *linha = &distancias[(size_t)i * n];
        int *linha_pais = &pais[(size_t)i * n];

        for (int j = 0; j < n; j++) {
            linha[j] = (i == j) ? 0.0 : INFINITY;
            linha_pais[j] = -1;
        }
    }

    for (int v = 0; v < n; v++) {
        double *linha = &distancias[(size_t)v * n];
        int *linha_pais = &pais[(size_t)v * n];

        for (size_t i = 0; i < grafo->listas[v].quantidade; i++) {
            Aresta aresta = grafo->listas[v].arestas[i];

            if (aresta.peso < linha[aresta.destino]) {
                linha[aresta.destino] = aresta.peso;
                linha_pais[aresta.destino] = v;
            }
        }
    }

    for (int k = 0; k < n; k++) {
        double *linha_k = &distancias[(size_t)k * n];
        int *pais_k = &pais[(size_t)k * n];

        for (int i = 0; i < n; i++) {
            double *linha_i = &distancias[(size_t)i * n];
            int *pais_i = &pais[(size_t)i * n];

            double dik = linha_i[k];

            if (!isfinite(dik)) {
                continue;
            }

            for (int j = 0; j < n; j++) {
                double dkj = linha_k[j];

                if (!isfinite(dkj)) {
                    continue;
                }

                double candidato = dik + dkj;

                if (candidato < linha_i[j]) {
                    linha_i[j] = candidato;
                    pais_i[j] = pais_k[j];
                }
            }
        }
    }

    for (int k = 0; k < n; k++) {
        if (distancias[(size_t)k * n + k] < 0.0) {
            ciclos[k] = 1;
            *ciclo_negativo = 1;
        }
    }

    if (*ciclo_negativo) {
        for (int k = 0; k < n; k++) {
            if (!ciclos[k]) {
                continue;
            }

            double *linha_k = &distancias[(size_t)k * n];

            for (int i = 0; i < n; i++) {
                double *linha_i = &distancias[(size_t)i * n];

                if (linha_i[k] == INFINITY) {
                    continue;
                }

                for (int j = 0; j < n; j++) {
                    if (linha_k[j] != INFINITY) {
                        linha_i[j] = -INFINITY;
                        pais[(size_t)i * n + j] = -1;
                    }
                }
            }
        }
    }

    fim = clock();

    if (tempo != NULL &&
        inicio != (clock_t)-1 &&
        fim != (clock_t)-1) {
        *tempo = (double)(fim - inicio) / CLOCKS_PER_SEC;
    }

    free(ciclos);

    return 1;
}
