
#include "grafo.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <errno.h>
#include <stdint.h>

static void definir_erro(char *erro, size_t tamanho, const char *mensagem) {
    if (erro != NULL && tamanho > 0) {
        snprintf(erro, tamanho, "%s", mensagem);
    }
}

void grafo_liberar(Grafo *grafo) {
    if (grafo == NULL) {
        return;
    }

    if (grafo->listas != NULL) {
        for (int i = 0; i < grafo->num_vertices; i++) {
            free(grafo->listas[i].arestas);
        }

        free(grafo->listas);
    }

    memset(grafo, 0, sizeof(Grafo));
}

int grafo_carregar(
    const char *caminho,
    Grafo *grafo,
    int direcionado,
    char *erro,
    size_t tamanho_erro
) {
    FILE *arquivo = NULL;
    Grafo novo = {0};

    size_t *graus = NULL;
    size_t *cursor = NULL;

    int quantidade_vertices;
    int origem, destino;
    int leitura;
    double peso;

    if (erro != NULL && tamanho_erro > 0) {
        erro[0] = '\0';
    }

    if (caminho == NULL || grafo == NULL) {
        definir_erro(erro, tamanho_erro, "Argumentos invalidos.");
        return 0;
    }

    arquivo = fopen(caminho, "r");

    if (arquivo == NULL) {
        if (erro != NULL && tamanho_erro > 0) {
            snprintf(
                erro,
                tamanho_erro,
                "Erro ao abrir arquivo: %s",
                strerror(errno)
            );
        }

        return 0;
    }

    if (fscanf(arquivo, "%d", &quantidade_vertices) != 1 ||
        quantidade_vertices <= 0) {
        definir_erro(erro, tamanho_erro, "Quantidade de vertices invalida.");
        goto erro_leitura;
    }

    novo.num_vertices = quantidade_vertices;
    novo.direcionado = direcionado != 0;

    graus = calloc((size_t)quantidade_vertices, sizeof(size_t));

    if (graus == NULL) {
        definir_erro(erro, tamanho_erro, "Erro ao alocar memoria.");
        goto erro_memoria;
    }

    while ((leitura = fscanf(
        arquivo, "%d %d %lf", &origem, &destino, &peso
    )) != EOF) {

        if (leitura != 3) {
            definir_erro(erro, tamanho_erro, "Formato de aresta invalido.");
            goto erro_leitura;
        }

        if (origem < 1 || origem > quantidade_vertices ||
            destino < 1 || destino > quantidade_vertices) {
            definir_erro(erro, tamanho_erro, "Vertice fora do intervalo permitido.");
            goto erro_leitura;
        }

        if (!isfinite(peso)) {
            definir_erro(erro, tamanho_erro, "Peso invalido.");
            goto erro_leitura;
        }

        origem--;
        destino--;

        if (graus[origem] == SIZE_MAX || novo.num_arcos == SIZE_MAX) {
            definir_erro(erro, tamanho_erro, "Quantidade de arestas excede o limite.");
            goto erro_leitura;
        }

        graus[origem]++;
        novo.num_arcos++;

        if (!novo.direcionado && origem != destino) {
            if (graus[destino] == SIZE_MAX || novo.num_arcos == SIZE_MAX) {
                definir_erro(erro, tamanho_erro, "Quantidade de arestas excede o limite.");
                goto erro_leitura;
            }

            graus[destino]++;
            novo.num_arcos++;
        }

        if (peso < 0) {
            novo.possui_peso_negativo = 1;
        }

        if (novo.num_arestas == SIZE_MAX) {
            definir_erro(erro, tamanho_erro, "Quantidade de arestas excede o limite.");
            goto erro_leitura;
        }

        novo.num_arestas++;
    }

    if (ferror(arquivo)) {
        definir_erro(erro, tamanho_erro, "Erro durante a leitura do arquivo.");
        goto erro_leitura;
    }

    fclose(arquivo);
    arquivo = NULL;

    novo.listas = calloc(
        (size_t)quantidade_vertices,
        sizeof(ListaAdjacencia)
    );

    if (novo.listas == NULL) {
        definir_erro(erro, tamanho_erro, "Erro ao alocar listas de adjacencia.");
        goto erro_memoria;
    }

    cursor = calloc((size_t)quantidade_vertices, sizeof(size_t));

    if (cursor == NULL) {
        definir_erro(erro, tamanho_erro, "Erro ao alocar memoria.");
        goto erro_memoria;
    }

    for (int i = 0; i < quantidade_vertices; i++) {
        if (graus[i] > 0) {
            if (graus[i] > SIZE_MAX / sizeof(Aresta)) {
                definir_erro(erro, tamanho_erro, "Tamanho de lista excede o limite.");
                goto erro_memoria;
            }

            novo.listas[i].arestas = malloc(
                graus[i] * sizeof(Aresta)
            );

            if (novo.listas[i].arestas == NULL) {
                definir_erro(erro, tamanho_erro, "Erro ao alocar arestas.");
                goto erro_memoria;
            }
        }

        novo.listas[i].quantidade = graus[i];
    }

    arquivo = fopen(caminho, "r");

    if (arquivo == NULL) {
        definir_erro(erro, tamanho_erro, "Erro ao reabrir arquivo.");
        goto erro_memoria;
    }

    int vertices_releitura;

    if (fscanf(arquivo, "%d", &vertices_releitura) != 1 ||
        vertices_releitura != quantidade_vertices) {
        definir_erro(erro, tamanho_erro, "Erro ao reler quantidade de vertices.");
        goto erro_leitura;
    }

    while ((leitura = fscanf(
        arquivo, "%d %d %lf", &origem, &destino, &peso
    )) != EOF) {

        if (leitura != 3) {
            definir_erro(erro, tamanho_erro, "Erro ao reler aresta.");
            goto erro_leitura;
        }

        origem--;
        destino--;

        if (origem < 0 || origem >= quantidade_vertices ||
            destino < 0 || destino >= quantidade_vertices ||
            cursor[origem] >= novo.listas[origem].quantidade) {
            definir_erro(erro, tamanho_erro, "Erro nos dados durante a releitura.");
            goto erro_leitura;
        }

        novo.listas[origem].arestas[cursor[origem]].destino = destino;
        novo.listas[origem].arestas[cursor[origem]].peso = peso;
        cursor[origem]++;

        if (!novo.direcionado && origem != destino) {
            if (cursor[destino] >= novo.listas[destino].quantidade) {
                definir_erro(erro, tamanho_erro, "Erro na lista de adjacencia.");
                goto erro_leitura;
            }

            novo.listas[destino].arestas[cursor[destino]].destino = origem;
            novo.listas[destino].arestas[cursor[destino]].peso = peso;
            cursor[destino]++;
        }
    }

    if (ferror(arquivo)) {
        definir_erro(erro, tamanho_erro, "Erro durante a segunda leitura.");
        goto erro_leitura;
    }

    fclose(arquivo);
    arquivo = NULL;

    free(graus);
    free(cursor);

    *grafo = novo;

    return 1;

erro_leitura:
    if (arquivo != NULL) {
        fclose(arquivo);
    }

erro_memoria:
    if (erro != NULL && tamanho_erro > 0 && erro[0] == '\0') {
        definir_erro(erro, tamanho_erro, "Falha inesperada ao carregar o grafo.");
    }

    free(graus);
    free(cursor);
    grafo_liberar(&novo);

    return 0;
}
