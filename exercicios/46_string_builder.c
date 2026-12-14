// EU AINDA NAO TERMINEI
// 46 - Texto que cresce (string builder)
//
// Junte o vetor dinâmico (29) com strings: um texto que cresce sozinho
// conforme você acrescenta pedaços. Acaba o problema de "será que o buffer
// tem espaço?". Toda linguagem moderna tem isso embutido; em C, você faz.
//
// Combinado ("invariante") da struct, que toda função deve manter:
//   - dados é NULL (texto vazio, nada alocado), ou aponta para um bloco de
//     cap bytes contendo uma string terminada em '\0';
//   - tam é o tamanho do texto, sem contar o '\0'. Logo tam + 1 <= cap.
//
// Para a versão com formato, o truque é chamar vsnprintf DUAS vezes:
//   n = vsnprintf(NULL, 0, fmt, ap)   com tamanho 0 ela só CALCULA quantos
//                                     caracteres o texto terá;
//   depois, garantido o espaço, vsnprintf de verdade no fim do texto.
// Uma va_list só pode ser percorrida uma vez: para a segunda chamada, faça
// antes uma cópia com va_copy(ap2, ap) (e dê va_end nas duas).
//
// TAREFA: implemente texto_anexa, texto_anexaf e texto_libera.
// DICA: Escreva primeiro uma auxiliar: static int reserva(Texto *t, size_t extra), que garante cap >= tam + extra + 1, dobrando a capacidade (comece em 16) com realloc. Devolve 0 se faltar memória.
// DICA: anexa: n = strlen(s); reserva(t, n); memcpy(t->dados + t->tam, s, n + 1); t->tam += n;
// DICA: anexaf: va_start, va_copy, n = vsnprintf(NULL, 0, fmt, ap), reserva(t, n), vsnprintf(t->dados + t->tam, n + 1, fmt, ap2), t->tam += n, e va_end nas duas listas.
#include <assert.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *dados;
    size_t tam;
    size_t cap;
} Texto;

void texto_inicia(Texto *t) {
    t->dados = NULL;
    t->tam = 0;
    t->cap = 0;
}

// Acrescenta s ao fim. Devolve 1, ou 0 se faltar memória.
int texto_anexa(Texto *t, const char *s) {
    (void)t;
    (void)s;
    return 0;
}

// Como texto_anexa, mas com formato no estilo printf.
int texto_anexaf(Texto *t, const char *fmt, ...) {
    (void)t;
    (void)fmt;
    return 0;
}

// Libera a memória e deixa o texto vazio.
void texto_libera(Texto *t) {
    (void)t;
}

int main(void) {
    Texto t;
    texto_inicia(&t);

    assert(texto_anexa(&t, "Olá"));
    assert(texto_anexa(&t, ", "));
    assert(texto_anexa(&t, "mundo"));
    assert(texto_anexa(&t, ""));
    assert(strcmp(t.dados, "Olá, mundo") == 0);
    assert(t.tam == strlen("Olá, mundo"));

    assert(texto_anexaf(&t, "! %d + %d = %d", 2, 3, 2 + 3));
    assert(strcmp(t.dados, "Olá, mundo! 2 + 3 = 5") == 0);

    texto_libera(&t);
    assert(t.dados == NULL && t.tam == 0 && t.cap == 0);

    for (int i = 0; i < 1000; i++)
        assert(texto_anexaf(&t, "%d,", i));
    assert(strncmp(t.dados, "0,1,2,3,", 8) == 0);
    assert(t.tam == 3890); // 10*2 + 90*3 + 900*4 caracteres
    assert(strcmp(t.dados + t.tam - 8, "998,999,") == 0);
    assert(t.tam + 1 <= t.cap);

    texto_libera(&t);
    return 0;
}
