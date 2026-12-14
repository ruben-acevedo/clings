// 45 - Fila circular
//
// Daqui em diante você constrói estruturas de dados completas, juntando o
// que aprendeu. São as peças de que programas grandes são feitos.
//
// FILA: o primeiro a entrar é o primeiro a sair (como fila de banco).
// A "fila circular" (ring buffer) usa um array fixo sem nunca deslocar os
// elementos: guarda o índice do primeiro (inicio) e a quantidade (tam).
//   - o próximo lugar livre fica em (inicio + tam) % CAP;
//   - ao tirar, inicio avança: inicio = (inicio + 1) % CAP.
// O % CAP faz os índices "darem a volta" ao chegar no fim do array.
// É usada em tudo que é buffer: teclado, áudio, rede, logs...
//
// TAREFA: implemente fila_poe e fila_tira.
// DICA: poe: se f->tam == CAP devolva 0; grave em f->dados[(f->inicio + f->tam) % CAP] e some 1 em tam.
// DICA: tira: se f->tam == 0 devolva 0; *x = f->dados[f->inicio]; avance inicio com % CAP e diminua tam.
#include <assert.h>

enum { CAP = 4 };

typedef struct {
    int dados[CAP];
    int inicio; // índice do elemento mais antigo
    int tam;    // quantos elementos há
} Fila;

// Põe x no fim da fila. Devolve 1, ou 0 se está cheia.
int fila_poe(Fila *f, int x) {
    if (f->tam == CAP)
        return 0;
    f->dados[(f->inicio + f->tam) % CAP] = x;
    f->tam++;
    return 1;
}

// Tira o elemento mais antigo e grava em *x. Devolve 1, ou 0 se está vazia.
int fila_tira(Fila *f, int *x) {
    if (f->tam == 0)
        return 0;
    *x = f->dados[f->inicio];
    f->inicio = (f->inicio + 1) % CAP;
    f->tam--;
    return 1;
}

int main(void) {
    Fila f = {0};
    int x = 0;
    assert(!fila_tira(&f, &x));

    for (int i = 1; i <= CAP; i++)
        assert(fila_poe(&f, i));
    assert(!fila_poe(&f, 99)); // cheia

    assert(fila_tira(&f, &x) && x == 1);
    assert(fila_tira(&f, &x) && x == 2);
    assert(fila_poe(&f, 5) && fila_poe(&f, 6)); // aqui os índices dão a volta
    for (int i = 3; i <= 6; i++)
        assert(fila_tira(&f, &x) && x == i);
    assert(f.tam == 0);

    for (int i = 0; i < 1000; i++) {
        assert(fila_poe(&f, i));
        assert(fila_tira(&f, &x) && x == i);
    }
    return 0;
}
