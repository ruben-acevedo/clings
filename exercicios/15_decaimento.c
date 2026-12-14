// EU AINDA NAO TERMINEI
// 15 - Arrays viram ponteiros
//
// sizeof(coisa) dá o tamanho em bytes. Para um array de verdade,
//   sizeof(v) / sizeof(v[0])
// dá o número de elementos.
//
// MAS: quando você passa um array para uma função, o que chega lá é só um
// ponteiro para o primeiro elemento (o array "decai" para ponteiro). O
// parâmetro "int v[]" é exatamente o mesmo que "int *v". Dentro da função,
// sizeof(v) é o tamanho de um PONTEIRO (8 bytes), não o do array.
// Por isso funções que recebem arrays recebem também o tamanho.
//
// TAREFA: conserte conta_pares para receber o tamanho como parâmetro, e
// calcule o tamanho em main (lá v ainda é um array de verdade).
// DICA: int conta_pares(const int *v, int n) e, em main, conta_pares(v, sizeof(v) / sizeof(v[0])).
#include <assert.h>

int conta_pares(int v[]) {
    int n = sizeof(v) / sizeof(v[0]);
    int pares = 0;
    for (int i = 0; i < n; i++)
        if (v[i] % 2 == 0)
            pares++;
    return pares;
}

int main(void) {
    int v[] = {2, 3, 4, 6, 7, 8, 10};
    assert(sizeof(v) / sizeof(v[0]) == 7);
    assert(conta_pares(v) == 5);
    return 0;
}
