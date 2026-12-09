
#ifndef HEAP_H
#define HEAP_H

#include <stddef.h>

typedef struct {
    int *vertices;
    int *posicoes;
    double *prioridades;
    size_t tamanho;
    size_t capacidade;
} Heap;

int heap_inicializar(Heap *heap, size_t capacidade);

void heap_liberar(Heap *heap);

int heap_vazio(const Heap *heap);

void heap_inserir(Heap *heap, int vertice, double prioridade);

int heap_extrair_minimo(Heap *heap, int *vertice, double *prioridade);

void heap_atualizar(Heap *heap, int vertice, double nova_prioridade);

#endif
