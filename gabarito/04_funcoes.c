// 04 - Funções
//
// Uma função tem tipo de retorno, nome e parâmetros:
//   int dobro(int n) { return n * 2; }
//
// O compilador lê o arquivo de cima para baixo: uma função precisa ser
// conhecida ANTES de ser chamada. Ou você a define acima de quem chama, ou
// escreve um "protótipo" (só a assinatura, com ';') no topo:
//   int dobro(int n);
//
// TAREFA: 1) faça main enxergar a função quadrado;
//         2) escreva a função media, que recebe dois double e devolve a média.
// DICA: Adicione os protótipos acima de main: int quadrado(int n); e o de media.
#include <assert.h>

int quadrado(int n);
double media(double a, double b);

int main(void) {
    assert(quadrado(4) == 16);
    assert(media(1.0, 2.0) == 1.5);
    assert(media(10.0, 0.0) == 5.0);
    return 0;
}

int quadrado(int n) {
    return n * n;
}

double media(double a, double b) {
    return (a + b) / 2;
}
