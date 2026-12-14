// EU AINDA NAO TERMINEI
// 40 - Montando strings com segurança: snprintf
//
// sprintf(destino, formato, ...) escreve o texto formatado numa string, mas
// não sabe o tamanho do destino: se o texto for maior, ela escreve além do
// buffer. NUNCA use sprintf (nem strcpy/strcat) com dados cujo tamanho
// você não controla.
//
// snprintf(destino, tamanho, formato, ...) recebe o tamanho do buffer e:
//   - nunca escreve mais que "tamanho" bytes, e sempre termina com '\0';
//   - devolve quantos caracteres o texto COMPLETO teria (sem o '\0').
// Logo, se o valor devolvido for >= tamanho, o texto foi cortado (truncado).
//
// Formatos mais comuns: %d int, %ld long, %zu size_t, %f double, %c char,
// %s string, %x hexadecimal, %p ponteiro, %% o próprio '%'.
//
// TAREFA: conserte formata para nunca estourar o buffer e devolver 1 se o
// texto coube inteiro, 0 se foi truncado.
// DICA: int n = snprintf(destino, tam, "%s <%s>", nome, email);
// DICA: Coube se n >= 0 && (size_t)n < tam.
#include <assert.h>
#include <stdio.h>
#include <string.h>

// Grava "nome <email>" em destino, que tem tam bytes.
int formata(char *destino, size_t tam, const char *nome, const char *email) {
    (void)tam;
    sprintf(destino, "%s <%s>", nome, email);
    return 1;
}

int main(void) {
    char pequeno[16];

    assert(formata(pequeno, sizeof pequeno, "Ana", "a@x.io") == 1);
    assert(strcmp(pequeno, "Ana <a@x.io>") == 0);

    assert(formata(pequeno, sizeof pequeno, "Bartolomeu", "bartolomeu@exemplo.com.br") == 0);
    assert(strlen(pequeno) == 15); // cortado, mas ainda uma string válida
    assert(strncmp(pequeno, "Bartolomeu <bar", 15) == 0);
    return 0;
}
