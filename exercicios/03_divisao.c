// EU AINDA NAO TERMINEI
// 03 - Divisão inteira, divisão real e resto
//
// Entre dois int, a divisão joga fora a parte fracionária: 7 / 2 dá 3.
// Se pelo menos um operando for double, a divisão é real: 7.0 / 2 dá 3.5.
// Para converter uma variável na hora, use um "cast": (double)soma.
// O operador % dá o resto da divisão inteira: 7 % 2 é 1.
//
// TAREFA: corrija as três contas (sem mudar os asserts).
// DICA: Em "double m = 7 / 2" a divisão inteira acontece ANTES de virar double.
// DICA: (double)soma / qtd converte soma primeiro; aí a divisão é real.
#include <assert.h>

int main(void) {
    double media = 7 / 2;
    assert(media == 3.5);

    int soma = 17, qtd = 4;
    double media2 = soma / qtd;
    assert(media2 == 4.25);

    int resto = 17 / 5; // deveria ser o resto da divisão de 17 por 5
    assert(resto == 2);
    return 0;
}
