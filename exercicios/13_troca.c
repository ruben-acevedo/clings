// EU AINDA NAO TERMINEI
// 13 - Ponteiros como parâmetros
//
// C passa argumentos POR VALOR: a função recebe CÓPIAS. Mudar a cópia não
// muda a variável de quem chamou. Para uma função alterar uma variável de
// fora, ela precisa receber o ENDEREÇO dessa variável (um ponteiro).
// O mesmo truque serve para "devolver" mais de um resultado: a função grava
// as respostas nos endereços recebidos ("parâmetros de saída").
//
// TAREFA: 1) conserte troca para trocar de verdade os valores de a e b
//            (mude também a chamada em main);
//         2) implemente divide, que grava o quociente e o resto de a / b.
// DICA: void troca(int *a, int *b), usando *a e *b lá dentro. Chame com troca(&a, &b).
// DICA: Em divide: *quociente = a / b;  *resto = a % b;
#include <assert.h>

void troca(int a, int b) {
    int tmp = a;
    a = b;
    b = tmp;
}

void divide(int a, int b, int *quociente, int *resto) {
    (void)a;
    (void)b;
    (void)quociente;
    (void)resto;
}

int main(void) {
    int a = 1, b = 2;
    troca(a, b);
    assert(a == 2 && b == 1);

    int q = 0, r = 0;
    divide(17, 5, &q, &r);
    assert(q == 3 && r == 2);
    return 0;
}
