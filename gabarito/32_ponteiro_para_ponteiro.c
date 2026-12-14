// 32 - Ponteiro para ponteiro
//
// Para uma função alterar um int de quem chamou, ela recebe int *.
// Para alterar um PONTEIRO de quem chamou, recebe o endereço do ponteiro:
// um ponteiro para ponteiro (struct no **).
//
// Em listas isso elimina os casos especiais. "cabeca" abaixo é o endereço
// do ponteiro que aponta para o nó atual: pode ser a variável da lista em
// main, ou o campo prox de algum nó. Tanto faz! Com
//   cabeca = &(*cabeca)->prox;
// você avança para "o endereço do ponteiro seguinte". Escrever em *cabeca
// religa a corrente naquele ponto, seja no começo, no meio ou no fim.
//
// TAREFA: 1) implemente insere_fim;
//         2) implemente remove_valor: remove o primeiro nó com esse valor;
//            devolve 1 se removeu, 0 se não achou.
// DICA: insere_fim: avance enquanto *cabeca != NULL; ao parar, *cabeca é justamente o ponteiro NULL do fim: grave o nó novo ali.
// DICA: remove_valor: ao achar ((*cabeca)->valor == valor), guarde o nó em morto, faça *cabeca = morto->prox e dê free(morto).
#include <assert.h>
#include <stdlib.h>

struct no {
    int valor;
    struct no *prox;
};

void insere_fim(struct no **cabeca, int valor) {
    struct no *novo = malloc(sizeof *novo);
    assert(novo != NULL);
    novo->valor = valor;
    novo->prox = NULL;
    while (*cabeca != NULL)
        cabeca = &(*cabeca)->prox;
    *cabeca = novo;
}

int remove_valor(struct no **cabeca, int valor) {
    for (; *cabeca != NULL; cabeca = &(*cabeca)->prox) {
        if ((*cabeca)->valor == valor) {
            struct no *morto = *cabeca;
            *cabeca = morto->prox;
            free(morto);
            return 1;
        }
    }
    return 0;
}

void libera(struct no *n) {
    while (n != NULL) {
        struct no *prox = n->prox;
        free(n);
        n = prox;
    }
}

int main(void) {
    struct no *l = NULL;
    for (int i = 1; i <= 4; i++)
        insere_fim(&l, i); // 1 -> 2 -> 3 -> 4
    assert(l && l->valor == 1 && l->prox->valor == 2);
    assert(l->prox->prox->prox->valor == 4);

    assert(remove_valor(&l, 1)); // o primeiro
    assert(l->valor == 2);
    assert(remove_valor(&l, 3)); // um do meio
    assert(l->valor == 2 && l->prox->valor == 4);
    assert(remove_valor(&l, 4)); // o último
    assert(l->valor == 2 && l->prox == NULL);
    assert(!remove_valor(&l, 99));

    assert(remove_valor(&l, 2));
    assert(l == NULL);
    libera(l);
    return 0;
}
