// EU AINDA NAO TERMINEI
// 48 - Árvore binária de busca
//
// Cada nó tem um valor e até dois filhos, com uma regra: tudo o que está
// na subárvore ESQUERDA é menor que o nó; tudo na DIREITA é maior. Para
// buscar, compare com o nó e desça para um lado só, descartando o outro.
// Numa árvore equilibrada, achar 1 item entre 1 milhão leva uns 20 passos.
//
// Como uma árvore é feita de árvores menores, as funções saem naturalmente
// recursivas: resolva para o nó atual e chame a si mesma para os filhos.
// O caso base é a árvore vazia (NULL).
//
// TAREFA: implemente as cinco funções.
// DICA: insere: se raiz == NULL, crie o nó (filhos NULL) e devolva-o. Senão: raiz->esq = insere(raiz->esq, valor) ou o mesmo à direita; devolva raiz.
// DICA: altura: 0 para NULL; senão 1 + a maior entre altura(esq) e altura(dir).
// DICA: em_ordem: visite a esquerda, depois grave o nó (saida[(*n)++] = raiz->valor), depois a direita. A regra da árvore faz o resultado sair ordenado.
// DICA: libera: libere os dois filhos ANTES do próprio nó.
#include <assert.h>
#include <stdlib.h>

typedef struct No {
    int valor;
    struct No *esq, *dir;
} No;

// Insere valor e devolve a raiz da árvore. Valor repetido é ignorado.
No *insere(No *raiz, int valor) {
    (void)valor;
    return raiz;
}

// 1 se a árvore contém valor, 0 se não.
int contem(const No *raiz, int valor) {
    (void)raiz;
    (void)valor;
    return 0;
}

// Número de níveis: árvore vazia tem 0; só a raiz, 1.
int altura(const No *raiz) {
    (void)raiz;
    return -1;
}

// Grava os valores em ordem crescente em saida, a partir da posição *n,
// e avança *n.
void em_ordem(const No *raiz, int *saida, int *n) {
    (void)raiz;
    (void)saida;
    (void)n;
}

void libera(No *raiz) {
    (void)raiz;
}

int main(void) {
    int valores[] = {50, 30, 70, 20, 40, 60, 80, 30};
    No *raiz = NULL;
    assert(altura(raiz) == 0);

    for (int i = 0; i < 8; i++)
        raiz = insere(raiz, valores[i]);

    assert(raiz != NULL && raiz->valor == 50);
    assert(contem(raiz, 60) && contem(raiz, 20) && contem(raiz, 50));
    assert(!contem(raiz, 65) && !contem(raiz, 0));
    assert(altura(raiz) == 3);

    int saida[16];
    int n = 0;
    em_ordem(raiz, saida, &n);
    assert(n == 7); // o 30 repetido não entrou
    for (int i = 0; i < 7; i++)
        assert(saida[i] == 20 + 10 * i);

    libera(raiz);
    return 0;
}
