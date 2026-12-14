// 49 - Escrevendo seu próprio alocador: a arena
//
// malloc/free por objeto é flexível, mas custa caro e convida a vazamentos.
// Muitos programas (compiladores, jogos, servidores) usam ARENAS: pede-se
// UM bloco grande de uma vez e as alocações são só "fatias" tiradas dele em
// sequência. Alocar é somar num contador. Não existe free individual:
// quando o trabalho termina (um quadro do jogo, uma requisição...), tudo é
// liberado de uma vez, reiniciando o contador.
//
// O detalhe técnico é o ALINHAMENTO: o processador exige (ou prefere) que
// um double fique num endereço múltiplo de 8, um int num múltiplo de 4...
// _Alignof(tipo) dá esse número. Antes de fatiar, arredonde a posição para
// cima até o próximo múltiplo do alinhamento. Para potências de 2:
//   alinhado = (pos + alinhamento - 1) & ~(alinhamento - 1)
// (é por causa disso que as structs têm "buracos" entre os campos.)
//
// TAREFA: implemente as quatro funções.
// DICA: inicia: malloc(cap) em base; guarde cap; usado = 0; devolva base != NULL.
// DICA: aloca: calcule o início alinhado a partir de a->usado. Se inicio > cap ou tam > cap - inicio, devolva NULL. Senão usado = inicio + tam e devolva a->base + inicio.
// DICA: reinicia: usado = 0 (o bloco continua lá).   libera: free(base) e zere os campos.
#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

typedef struct {
    unsigned char *base; // o bloco grande
    size_t cap;          // tamanho do bloco
    size_t usado;        // quantos bytes já foram fatiados
} Arena;

// Reserva um bloco de cap bytes. Devolve 1, ou 0 se faltar memória.
int arena_inicia(Arena *a, size_t cap) {
    a->base = malloc(cap);
    a->cap = cap;
    a->usado = 0;
    return a->base != NULL;
}

// Devolve tam bytes, num endereço múltiplo de alinhamento (uma potência
// de 2). Devolve NULL se não couber.
void *arena_aloca(Arena *a, size_t tam, size_t alinhamento) {
    size_t inicio = (a->usado + alinhamento - 1) & ~(alinhamento - 1);
    if (inicio > a->cap || tam > a->cap - inicio)
        return NULL;
    a->usado = inicio + tam;
    return a->base + inicio;
}

// "Libera" todas as alocações de uma vez; a arena pode ser reusada.
void arena_reinicia(Arena *a) {
    a->usado = 0;
}

// Devolve o bloco ao sistema.
void arena_libera(Arena *a) {
    free(a->base);
    a->base = NULL;
    a->cap = 0;
    a->usado = 0;
}

int main(void) {
    Arena a;
    assert(arena_inicia(&a, 64));

    char *c = arena_aloca(&a, 1, 1);
    double *d = arena_aloca(&a, sizeof *d, _Alignof(double));
    assert(c != NULL && d != NULL);
    assert((uintptr_t)d % _Alignof(double) == 0);
    assert((unsigned char *)d - (unsigned char *)c == (ptrdiff_t)_Alignof(double));
    *c = 'x';
    *d = 3.5;

    int *v = arena_aloca(&a, 10 * sizeof *v, _Alignof(int));
    assert(v != NULL);
    for (int i = 0; i < 10; i++)
        v[i] = i;
    assert(*c == 'x' && *d == 3.5); // nada foi pisado

    assert(a.usado == 56);
    assert(arena_aloca(&a, 16, 1) == NULL); // não cabe
    assert(arena_aloca(&a, 8, 1) != NULL);  // cabe certinho
    assert(arena_aloca(&a, 1, 1) == NULL);  // lotou

    arena_reinicia(&a);
    assert(arena_aloca(&a, 1, 1) == (void *)c); // voltou ao começo do bloco

    arena_libera(&a);
    assert(a.base == NULL && a.cap == 0 && a.usado == 0);
    return 0;
}
