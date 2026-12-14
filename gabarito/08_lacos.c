// 08 - Laços: for, while, do-while
//
//   for (int i = 0; i < n; i++) { ... }   // quando você sabe quantas voltas
//   while (condição) { ... }              // testa antes de cada volta
//   do { ... } while (condição);          // roda ao menos uma vez
// break sai do laço; continue pula para a próxima volta.
//
// TAREFA: 1) conserte soma_ate (deve somar 1 + 2 + ... + n);
//         2) implemente conta_digitos (0 tem 1 dígito; 12345 tem 5);
//         3) implemente eh_primo (1 se n é primo, 0 se não).
// DICA: soma_ate para uma volta antes da hora. Olhe a condição do for.
// DICA: conta_digitos: divida n por 10 até chegar a 0, contando as voltas (do-while cai bem).
// DICA: eh_primo: n < 2 não é primo; teste se algum i de 2 até n-1 divide n (n % i == 0).
#include <assert.h>

int soma_ate(int n) {
    int total = 0;
    for (int i = 1; i <= n; i++)
        total += i;
    return total;
}

int conta_digitos(int n) {
    int digitos = 0;
    do {
        digitos++;
        n /= 10;
    } while (n != 0);
    return digitos;
}

int eh_primo(int n) {
    if (n < 2)
        return 0;
    for (int i = 2; i * i <= n; i++)
        if (n % i == 0)
            return 0;
    return 1;
}

int main(void) {
    assert(soma_ate(1) == 1);
    assert(soma_ate(10) == 55);

    assert(conta_digitos(0) == 1);
    assert(conta_digitos(7) == 1);
    assert(conta_digitos(12345) == 5);

    assert(!eh_primo(0) && !eh_primo(1));
    assert(eh_primo(2) && eh_primo(3) && eh_primo(97));
    assert(!eh_primo(4) && !eh_primo(91));
    return 0;
}
