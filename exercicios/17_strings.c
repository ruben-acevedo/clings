// EU AINDA NAO TERMINEI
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
    (void)s;
    return 0;
}

// Quantas vezes o caractere c aparece em s.
int conta_char(const char *s, char c) {
    (void)s;
    (void)c;
    return 0;
}

int main(void) {
    assert(sizeof("abc") == 4); // três letras + '\0'

    assert(meu_strlen("") == 0);
    assert(meu_strlen("clings") == 6);

    assert(conta_char("banana", 'a') == 3);
    assert(conta_char("banana", 'x') == 0);
    return 0;
}
