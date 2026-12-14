// Implementação do módulo pilha.
#include "pilha.h"

// Auxiliar interna: "static" a esconde dos outros arquivos.
static int cheia(const Pilha *p) {
    return p->topo == PILHA_MAX;
}

void pilha_inicia(Pilha *p) {
    p->topo = 0;
}

int pilha_empilha(Pilha *p, int valor) {
    if (cheia(p))
        return 0;
    p->itens[p->topo++] = valor;
    return 1;
}

int pilha_desempilha(Pilha *p, int *valor) {
    if (p->topo == 0)
        return 0;
    *valor = p->itens[--p->topo];
    return 1;
}
