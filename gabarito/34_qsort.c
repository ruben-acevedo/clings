// 34 - qsort e void *
//
// A biblioteca padrão ordena QUALQUER array com uma função só:
//   qsort(array, quantos, tamanho_de_cada, comparador);
// Como ela não conhece o tipo dos elementos, trabalha com void *: um
// "ponteiro genérico", que aponta para algo de tipo desconhecido. Você
// fornece o comparador, que recebe dois void * (apontando para dois
// elementos), converte para o tipo real e devolve:
//   negativo se a vem antes de b;  0 se empatam;  positivo se a vem depois.
//
// Armadilha: "return x - y;" parece esperto, mas estoura com valores
// extremos (INT_MIN - 1...). O jeito seguro: (x > y) - (x < y).
//
// TAREFA: 1) compara_int: ordem crescente;
//         2) compara_jogador: mais pontos primeiro; no empate, nome em ordem alfabética.
// DICA: compara_int: int x = *(const int *)a, y = *(const int *)b; return (x > y) - (x < y);
// DICA: compara_jogador: const Jogador *x = a, *y = b; se os pontos diferem, decida por eles (invertido!); senão return strcmp(x->nome, y->nome);
#include <assert.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char nome[16];
    int pontos;
} Jogador;

int compara_int(const void *a, const void *b) {
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);
}

int compara_jogador(const void *a, const void *b) {
    const Jogador *x = a, *y = b;
    if (x->pontos != y->pontos)
        return (x->pontos < y->pontos) - (x->pontos > y->pontos);
    return strcmp(x->nome, y->nome);
}

int main(void) {
    int v[] = {5, INT_MAX, -3, INT_MIN, 0, 5};
    qsort(v, 6, sizeof v[0], compara_int);
    assert(v[0] == INT_MIN && v[1] == -3 && v[2] == 0);
    assert(v[3] == 5 && v[4] == 5 && v[5] == INT_MAX);

    Jogador js[] = {{"Bia", 30}, {"Alan", 50}, {"Caio", 30}, {"Duda", 70}, {"Ana", 30}};
    qsort(js, 5, sizeof js[0], compara_jogador);
    const char *esperado[] = {"Duda", "Alan", "Ana", "Bia", "Caio"};
    for (int i = 0; i < 5; i++)
        assert(strcmp(js[i].nome, esperado[i]) == 0);
    return 0;
}
