// 17 - Strings
//
// C não tem um tipo "string". Uma string é um array de char terminado pelo
// caractere '\0' (código zero). "abc" ocupa 4 bytes: 'a' 'b' 'c' '\0'.
// Quem percorre uma string não sabe o tamanho de antemão: anda até achar
// o '\0'. Se o '\0' faltar, a função segue lendo memória alheia.
// size_t é o tipo inteiro sem sinal usado para tamanhos e índices.
//
// TAREFA: implemente as duas funções sem usar <string.h>.
// DICA: meu_strlen: conte posições enquanto s[n] != '\0'.
// DICA: conta_char: percorra do mesmo jeito, somando 1 quando s[i] == c.
#include <assert.h>
#include <stddef.h>

// Número de caracteres antes do '\0'.
size_t meu_strlen(const char *s) {
    size_t n = 0;
    while (s[n] != '\0')
        n++;
    return n;
}

// Quantas vezes o caractere c aparece em s.
int conta_char(const char *s, char c) {
    int total = 0;
    for (size_t i = 0; s[i] != '\0'; i++)
        if (s[i] == c)
            total++;
    return total;
}

int main(void) {
    assert(sizeof("abc") == 4); // três letras + '\0'

    assert(meu_strlen("") == 0);
    assert(meu_strlen("clings") == 6);

    assert(conta_char("banana", 'a') == 3);
    assert(conta_char("banana", 'x') == 0);
    return 0;
}
