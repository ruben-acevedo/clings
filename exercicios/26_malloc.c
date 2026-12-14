// EU AINDA NAO TERMINEI
// 26 - Memória dinâmica: malloc e free
//
// Variáveis locais moram na PILHA: somem quando a função retorna e têm
// tamanho fixo. Quando a memória precisa sobreviver à função, ou o tamanho
// só é conhecido com o programa rodando, pedimos memória do HEAP:
//   int *v = malloc(n * sizeof *v);   // espaço para n ints (não inicializado!)
//   if (v == NULL) { ...faltou memória... }
//   ...
//   free(v);                          // devolve a memória
// A regra de ouro: todo malloc precisa de exatamente um free. Esquecer o
// free é um "vazamento" (leak): o programa vai engordando até cair.
// Os exercícios rodam com um detector de vazamentos.
//
// TAREFA: o programa funciona, mas vaza memória. Conserte.
// DICA: Quem chamou cria_quadrados ficou dono da memória: main precisa dar free(v) depois de usar.
#include <assert.h>
#include <stdlib.h>

int *cria_quadrados(int n) {
    int *v = malloc(n * sizeof *v);
    assert(v != NULL);
    for (int i = 0; i < n; i++)
        v[i] = i * i;
    return v;
}

int main(void) {
    int *v = cria_quadrados(4);
    assert(v[3] == 9);
    return 0;
}
