// 27 - Ponteiros pendurados
//
// Um ponteiro "pendurado" (dangling) aponta para memória que não vale mais.
// As duas formas clássicas:
//   1) devolver o endereço de uma variável LOCAL: ela morre no return, e o
//      ponteiro passa a apontar para lixo;
//   2) usar a memória DEPOIS do free ("use after free").
// Os dois são bugs graves e traiçoeiros: às vezes parecem funcionar.
//
// snprintf(buf, tamanho, formato, ...) funciona como printf, mas escreve
// na string buf (mais no exercício 40).
//
// TAREFA: 1) saudacao devolve o endereço de um array local. Faça-a devolver
//            memória do heap (quem chama já dá o free);
//         2) em main, o valor de *p é lido depois do free. Reordene.
// DICA: Troque "char buf[64];" por char *buf = malloc(64); e confira se não veio NULL.
// DICA: Faça o assert(*p == 7) antes do free(p).
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *saudacao(const char *nome) {
    char *buf = malloc(64);
    assert(buf != NULL);
    snprintf(buf, 64, "Olá, %s!", nome);
    return buf;
}

int main(void) {
    char *s = saudacao("Ana");
    assert(strcmp(s, "Olá, Ana!") == 0);
    free(s);

    int *p = malloc(sizeof *p);
    assert(p != NULL);
    *p = 7;
    assert(*p == 7);
    free(p);
    return 0;
}
