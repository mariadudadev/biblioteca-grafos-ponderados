#include "heap.h"

#include <stdlib.h>
#include <math.h>

static void trocar(Heap *heap, size_t i, size_t j) {
    int temp = heap->vertices[i];
    heap->vertices[i] = heap->vertices[j];
    heap->vertices[j] = temp;

    heap->posicoes[heap->vertices[i]] = (int)i;
    heap->posicoes[heap->vertices[j]] = (int)j;
}

static void subir(Heap *heap, size_t i) {
    while (i > 0) {
        size_t pai = (i - 1) / 2;

        if (heap->prioridades[heap->vertices[pai]] <=
            heap->prioridades[heap->vertices[i]]) {
            break;
        }

        trocar(heap, i, pai);
        i = pai;
    }
}

static void descer(Heap *heap, size_t i) {
    while (1) {
        size_t esquerda = 2 * i + 1;
        size_t direita = 2 * i + 2;
        size_t menor = i;

        if (esquerda < heap->tamanho &&
            heap->prioridades[heap->vertices[esquerda]] <
            heap->prioridades[heap->vertices[menor]]) {
            menor = esquerda;
        }

        if (direita < heap->tamanho &&
            heap->prioridades[heap->vertices[direita]] <
            heap->prioridades[heap->vertices[menor]]) {
            menor = direita;
        }

        if (menor == i)
            break;

        trocar(heap, i, menor);
        i = menor;
    }
}

int heap_inicializar(Heap *heap, size_t capacidade) {
    if (heap == NULL || capacidade == 0)
        return 0;

    heap->vertices = malloc(capacidade * sizeof(int));
    heap->posicoes = malloc(capacidade * sizeof(int));
    heap->prioridades = malloc(capacidade * sizeof(double));

    if (heap->vertices == NULL ||
        heap->posicoes == NULL ||
        heap->prioridades == NULL) {
        heap_liberar(heap);
        return 0;
    }

    heap->tamanho = 0;
    heap->capacidade = capacidade;

    for (size_t i = 0; i < capacidade; i++) {
        heap->posicoes[i] = -1;
        heap->prioridades[i] = INFINITY;
    }

    return 1;
}

void heap_liberar(Heap *heap) {
    if (heap == NULL)
        return;

    free(heap->vertices);
    free(heap->posicoes);
    free(heap->prioridades);

    heap->vertices = NULL;
    heap->posicoes = NULL;
    heap->prioridades = NULL;
    heap->tamanho = 0;
    heap->capacidade = 0;
}

int heap_vazio(const Heap *heap) {
    return heap == NULL || heap->tamanho == 0;
}

void heap_inserir(Heap *heap, int vertice, double prioridade) {
    if (heap == NULL || vertice < 0 ||
        (size_t)vertice >= heap->capacidade)
        return;

    if (heap->posicoes[vertice] != -1) {
        heap_atualizar(heap, vertice, prioridade);
        return;
    }

    if (heap->tamanho >= heap->capacidade)
        return;

    size_t i = heap->tamanho++;

    heap->vertices[i] = vertice;
    heap->posicoes[vertice] = (int)i;
    heap->prioridades[vertice] = prioridade;

    subir(heap, i);
}

int heap_extrair_minimo(
    Heap *heap,
    int *vertice,
    double *prioridade
) {
    if (heap_vazio(heap) || vertice == NULL)
        return 0;

    *vertice = heap->vertices[0];

    if (prioridade != NULL)
        *prioridade = heap->prioridades[*vertice];

    heap->posicoes[*vertice] = -1;

    heap->tamanho--;

    if (heap->tamanho > 0) {
        heap->vertices[0] = heap->vertices[heap->tamanho];
        heap->posicoes[heap->vertices[0]] = 0;
        descer(heap, 0);
    }

    return 1;
}

void heap_atualizar(
    Heap *heap,
    int vertice,
    double nova_prioridade
) {
    if (heap == NULL || vertice < 0 ||
        (size_t)vertice >= heap->capacidade)
        return;

    int posicao = heap->posicoes[vertice];

    if (posicao == -1)
        return;

    if (nova_prioridade >= heap->prioridades[vertice])
        return;

    heap->prioridades[vertice] = nova_prioridade;

    subir(heap, (size_t)posicao);
}
