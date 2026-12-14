// 38 - Tratamento de erros
//
// C não tem exceções. A convenção é: a função DEVOLVE um código dizendo se
// deu certo, e entrega o resultado por um parâmetro de saída. Quem chama é
// obrigado a conferir o código. Um enum deixa os códigos legíveis.
//
// Muitas funções da biblioteca avisam do erro pela variável global errno
// (<errno.h>). Exemplo importante: strtol, o jeito correto de converter
// texto em número (atoi não avisa de erro nenhum!):
//   char *fim;
//   errno = 0;
//   long v = strtol(texto, &fim, 10);   // base 10
//   - fim passa a apontar para o primeiro caractere NÃO convertido;
//   - se fim == texto, nada foi convertido;
//   - se *fim != '\0', sobrou lixo depois do número;
//   - se errno == ERANGE, o número não coube num long.
//
// TAREFA: implemente converte, seguindo o contrato do comentário dela.
// DICA: Teste nesta ordem: texto vazio; strtol; formato (fim == texto ou *fim != '\0'); faixa (errno == ERANGE, ou v fora de INT_MIN..INT_MAX).
// DICA: Só grave em *saida no caminho de sucesso.
#include <assert.h>
#include <errno.h>
#include <limits.h>
#include <stdlib.h>

typedef enum { OK, ERRO_VAZIO, ERRO_FORMATO, ERRO_FAIXA } Status;

// Converte texto (base 10) em int e grava em *saida.
// Devolve OK, ou: ERRO_VAZIO se texto é "", ERRO_FORMATO se não é um número
// inteiro do começo ao fim, ERRO_FAIXA se não cabe num int.
// Em caso de erro, *saida não é alterado.
Status converte(const char *texto, int *saida) {
    if (*texto == '\0')
        return ERRO_VAZIO;
    char *fim;
    errno = 0;
    long v = strtol(texto, &fim, 10);
    if (fim == texto || *fim != '\0')
        return ERRO_FORMATO;
    if (errno == ERANGE || v < INT_MIN || v > INT_MAX)
        return ERRO_FAIXA;
    *saida = (int)v;
    return OK;
}

int main(void) {
    int n = 0;
    assert(converte("42", &n) == OK && n == 42);
    assert(converte("-17", &n) == OK && n == -17);

    assert(converte("", &n) == ERRO_VAZIO);
    assert(converte("abc", &n) == ERRO_FORMATO);
    assert(converte("12abc", &n) == ERRO_FORMATO);
    assert(converte("3000000000", &n) == ERRO_FAIXA);
    assert(converte("99999999999999999999999", &n) == ERRO_FAIXA);
    assert(n == -17); // os erros não mexeram em n
    return 0;
}
