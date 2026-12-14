// 37 - Funções com número variável de argumentos
//
// printf aceita quantos argumentos você quiser. Você também pode: declare
// os parâmetros fixos seguidos de "..." e use <stdarg.h> para ler o resto:
//   va_list ap;
//   va_start(ap, ultimo_parametro_fixo);
//   int x = va_arg(ap, int);     // lê o próximo, dizendo o tipo
//   va_end(ap);
// A função NÃO sabe quantos argumentos vieram nem de que tipo: alguém tem
// que contar (aqui, o parâmetro qtd; no printf, a string de formato). Se
// você pedir o tipo errado ou ler além do que veio, é comportamento indefinido.
//
// TAREFA: 1) soma: soma qtd inteiros;
//         2) media: média de qtd valores double (qtd >= 1).
// DICA: Depois do va_start, um for de 0 a qtd com total += va_arg(ap, int); e não esqueça o va_end.
// DICA: Em media, leia com va_arg(ap, double) e divida o total por qtd.
#include <assert.h>
#include <stdarg.h>

int soma(int qtd, ...) {
    va_list ap;
    va_start(ap, qtd);
    int total = 0;
    for (int i = 0; i < qtd; i++)
        total += va_arg(ap, int);
    va_end(ap);
    return total;
}

double media(int qtd, ...) {
    va_list ap;
    va_start(ap, qtd);
    double total = 0;
    for (int i = 0; i < qtd; i++)
        total += va_arg(ap, double);
    va_end(ap);
    return total / qtd;
}

int main(void) {
    assert(soma(0) == 0);
    assert(soma(3, 10, 20, 30) == 60);
    assert(soma(5, 1, 1, 1, 1, 1) == 5);

    assert(media(2, 1.0, 2.0) == 1.5);
    assert(media(4, 1.0, 2.0, 3.0, 4.0) == 2.5);
    return 0;
}
