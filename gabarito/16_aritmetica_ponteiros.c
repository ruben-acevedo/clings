// 16 - Aritmética de ponteiros
//
// Somar 1 a um ponteiro avança UM ELEMENTO (não um byte): se p aponta para
// v[0], p + 1 aponta para v[1]. Na verdade v[i] é só outra forma de
// escrever *(v + i).
// Subtrair dois ponteiros do mesmo array dá a distância em elementos.
// Um jeito comum de descrever um trecho de array é o par [inicio, fim):
// inicio aponta para o primeiro elemento e fim para UM DEPOIS do último
// (pode-se apontar para lá, mas não ler de lá).
// "const int *p" significa: através de p só se lê, não se altera.
//
// TAREFA: 1) implemente procura: devolve um ponteiro para a primeira
//            ocorrência de x em [inicio, fim), ou NULL se não houver;
//         2) implemente inverte: inverte o array no próprio lugar.
// DICA: procura: for (const int *p = inicio; p != fim; p++) if (*p == x) return p;
// DICA: inverte: um ponteiro no começo, outro no último elemento (v + n - 1); troque os valores e aproxime os dois enquanto esq < dir.
#include <assert.h>
#include <stddef.h>

const int *procura(const int *inicio, const int *fim, int x) {
    for (const int *p = inicio; p != fim; p++)
        if (*p == x)
            return p;
    return NULL;
}

void inverte(int *v, int n) {
    int *esq = v, *dir = v + n - 1;
    while (esq < dir) {
        int tmp = *esq;
        *esq = *dir;
        *dir = tmp;
        esq++;
        dir--;
    }
}

int main(void) {
    int v[5] = {10, 20, 30, 40, 50};
    assert(*(v + 2) == 30);

    const int *p = procura(v, v + 5, 40);
    assert(p != NULL && *p == 40);
    assert(p - v == 3);
    assert(procura(v, v + 5, 99) == NULL);

    inverte(v, 5);
    assert(v[0] == 50 && v[1] == 40 && v[2] == 30 && v[3] == 20 && v[4] == 10);

    int w[4] = {1, 2, 3, 4};
    inverte(w, 4);
    assert(w[0] == 4 && w[1] == 3 && w[2] == 2 && w[3] == 1);
    return 0;
}
