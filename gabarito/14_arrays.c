// 14 - Arrays
//
// Um array é uma sequência de elementos do mesmo tipo, lado a lado na memória:
//   int v[5] = {1, 2, 3, 4, 5};
// Os índices vão de 0 a tamanho-1. C NÃO confere os limites: ler v[5] aqui
// é ler memória que não é sua. Às vezes "funciona", às vezes explode. Os
// exercícios rodam com o AddressSanitizer, que denuncia esse tipo de acesso.
// O array não sabe o próprio tamanho: quem o recebe precisa receber n junto.
//
// TAREFA: 1) conserte soma (o sanitizer vai apontar o problema);
//         2) implemente maior, que devolve o maior elemento (n >= 1).
// DICA: Com n elementos, o último índice válido é n - 1. Compare i < n, não i <= n.
// DICA: Em maior, comece com m = v[0] e percorra do índice 1 em diante. Não comece com 0: e se todos forem negativos?
#include <assert.h>

int soma(const int v[], int n) {
    int total = 0;
    for (int i = 0; i < n; i++)
        total += v[i];
    return total;
}

int maior(const int v[], int n) {
    int m = v[0];
    for (int i = 1; i < n; i++)
        if (v[i] > m)
            m = v[i];
    return m;
}

int main(void) {
    int v[5] = {1, 2, 3, 4, 5};
    assert(soma(v, 5) == 15);
    assert(maior(v, 5) == 5);

    int negativos[3] = {-7, -2, -9};
    assert(maior(negativos, 3) == -2);
    return 0;
}
