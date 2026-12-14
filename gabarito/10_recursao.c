// 10 - Recursão
//
// Uma função pode chamar a si mesma. Toda recursão precisa de:
//   1) um CASO BASE, que responde direto e encerra as chamadas;
//   2) um passo que chama a função com um problema MENOR.
// Sem caso base, as chamadas se empilham até a memória da pilha acabar
// ("stack overflow").
//
// TAREFA: 1) conserte fatorial (falta o caso base);
//         2) implemente fib: fib(0) = 0, fib(1) = 1, fib(n) = fib(n-1) + fib(n-2);
//         3) implemente mdc (máximo divisor comum) com o algoritmo de
//            Euclides: mdc(a, 0) = a; mdc(a, b) = mdc(b, a % b).
// DICA: fatorial: if (n <= 1) return 1;
// DICA: Em fib e mdc, escreva primeiro o(s) caso(s) base com if, depois a chamada recursiva.
#include <assert.h>

int fatorial(int n) {
    if (n <= 1)
        return 1;
    return n * fatorial(n - 1);
}

int fib(int n) {
    if (n < 2)
        return n;
    return fib(n - 1) + fib(n - 2);
}

int mdc(int a, int b) {
    if (b == 0)
        return a;
    return mdc(b, a % b);
}

int main(void) {
    assert(fatorial(0) == 1);
    assert(fatorial(5) == 120);

    assert(fib(0) == 0 && fib(1) == 1 && fib(2) == 1);
    assert(fib(10) == 55);

    assert(mdc(48, 18) == 6);
    assert(mdc(17, 5) == 1);
    assert(mdc(9, 0) == 9);
    return 0;
}
