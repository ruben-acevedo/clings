// Interface do módulo pilha: uma pilha de ints de tamanho fixo.
#ifndef PILHA_H
#define PILHA_H

#define PILHA_MAX 8

typedef struct {
    int itens[PILHA_MAX];
    int topo; // quantos itens há na pilha
} Pilha;

void pilha_inicia(Pilha *p);

// Põe valor no topo. Devolve 1, ou 0 se a pilha está cheia.
int pilha_empilha(Pilha *p, int valor);

// Tira o valor do topo e grava em *valor. Devolve 1, ou 0 se a pilha está vazia.
int pilha_desempilha(Pilha *p, int *valor);

#endif
