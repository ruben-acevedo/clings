#include "relatorio.h"

int relatorio_soma(const Pilha *p) {
    int total = 0;
    for (int i = 0; i < p->topo; i++)
        total += p->itens[i];
    return total;
}
