// EU AINDA NAO TERMINEI
// 09 - Limites dos tipos e overflow
//
// Cada tipo tem um tamanho fixo. Um int costuma ter 32 bits: vai de
// INT_MIN (-2147483648) a INT_MAX (2147483647), definidos em <limits.h>.
// long long tem pelo menos 64 bits (até uns 9 quintilhões).
//
// Passar do limite de um inteiro COM sinal é "comportamento indefinido":
// o padrão de C não diz o que acontece, e o programa pode fazer qualquer
// coisa. Os exercícios rodam com um detector (UBSan) que aborta nesses casos.
// Inteiros SEM sinal (unsigned) dão a volta: 255 + 1 num unsigned char é 0.
//
// TAREFA: 1) fatorial estoura para n grande: use um tipo maior na conta;
//         2) soma_cabe deve dizer se a + b cabe num int SEM fazer a soma
//            estourar (a e b são >= 0).
// DICA: Em fatorial, a variável r é int. Troque o tipo dela.
// DICA: a + b <= INT_MAX é o mesmo que a <= INT_MAX - b, e esta conta não estoura.
#include <assert.h>
#include <limits.h>

long long fatorial(int n) {
    int r = 1;
    for (int i = 2; i <= n; i++)
        r *= i;
    return r;
}

int soma_cabe(int a, int b) {
    int soma = a + b;
    return soma >= 0;
}

int main(void) {
    unsigned char u = 255;
    u++; // sem sinal: dá a volta, sem erro
    assert(u == 0);

    assert(fatorial(5) == 120);
    assert(fatorial(15) == 1307674368000LL);

    assert(soma_cabe(1, 2));
    assert(soma_cabe(INT_MAX - 1, 1));
    assert(!soma_cabe(INT_MAX, 1));
    return 0;
}
