// 31 - Lista ligada
//
// Uma lista ligada é uma corrente de "nós" espalhados pelo heap. Cada nó
// guarda um valor e um ponteiro para o próximo; o último aponta para NULL.
// A lista inteira é representada pelo ponteiro para o primeiro nó (a
// "cabeça"); lista vazia é NULL.
// Repare que a struct se refere a si mesma: struct no *prox.
// Comparada ao array: inserir no começo é instantâneo, mas não há acesso
// direto ao i-ésimo elemento: é preciso caminhar.
//
// TAREFA: implemente empilha, tamanho e libera.
// DICA: empilha: aloque um nó, guarde o valor, aponte novo->prox para a cabeça antiga e devolva o novo.
// DICA: tamanho: caminhe com for (; n != NULL; n = n->prox) contando.
// DICA: libera: guarde n->prox ANTES de dar free(n), senão você perde o resto da lista.
#include <assert.h>
#include <stdlib.h>

struct no {
    int valor;
    struct no *prox;
};

// Insere valor no começo da lista e devolve a nova cabeça.
struct no *empilha(struct no *cabeca, int valor) {
    struct no *novo = malloc(sizeof *novo);
    assert(novo != NULL);
    novo->valor = valor;
    novo->prox = cabeca;
    return novo;
}

int tamanho(const struct no *n) {
    int total = 0;
    for (; n != NULL; n = n->prox)
        total++;
    return total;
}

// Libera todos os nós.
void libera(struct no *n) {
    while (n != NULL) {
        struct no *prox = n->prox;
        free(n);
        n = prox;
    }
}

int main(void) {
    struct no *l = NULL;
    assert(tamanho(l) == 0);

    for (int i = 1; i <= 3; i++)
        l = empilha(l, i);

    assert(tamanho(l) == 3);
    assert(l && l->valor == 3 && l->prox->valor == 2 && l->prox->prox->valor == 1);
    assert(l->prox->prox->prox == NULL);
    libera(l);
    return 0;
}
