// 28 - Strings no heap e "quem é o dono?"
//
// Para criar uma string nova no heap: aloque strlen(s) + 1 bytes (não
// esqueça o '\0'!) e copie o conteúdo.
//
// Em C, toda função que devolve memória alocada precisa deixar claro QUEM
// deve liberá-la. A convenção é escrever isso no comentário da função.
// Aqui, as duas funções devolvem memória que passa a ser de quem chamou:
// main é quem dá o free.
//
// TAREFA: implemente as duas funções. Em caso de falta de memória, devolva NULL.
// DICA: duplica: malloc(strlen(s) + 1), confira NULL, strcpy.
// DICA: concatena: malloc(strlen(a) + strlen(b) + 1), strcpy de a, strcat de b.
#include <assert.h>
#include <stdlib.h>
#include <string.h>

// Devolve uma cópia de s, alocada com malloc. Quem chama libera.
char *duplica(const char *s) {
    char *copia = malloc(strlen(s) + 1);
    if (copia == NULL)
        return NULL;
    strcpy(copia, s);
    return copia;
}

// Devolve uma string nova com a seguido de b. Quem chama libera.
char *concatena(const char *a, const char *b) {
    char *r = malloc(strlen(a) + strlen(b) + 1);
    if (r == NULL)
        return NULL;
    strcpy(r, a);
    strcat(r, b);
    return r;
}

int main(void) {
    char original[] = "clings";
    char *d = duplica(original);
    assert(d != NULL && d != original);
    assert(strcmp(d, "clings") == 0);
    original[0] = 'X'; // a cópia é independente
    assert(d[0] == 'c');
    free(d);

    char *c = concatena("bom ", "dia");
    assert(c != NULL && strcmp(c, "bom dia") == 0);
    free(c);

    char *v = concatena("", "");
    assert(v != NULL && strcmp(v, "") == 0);
    free(v);
    return 0;
}
