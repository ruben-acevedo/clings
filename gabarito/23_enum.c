// 23 - enum
//
// Um enum dá nomes a uma lista de valores inteiros:
//   typedef enum { VERMELHO, AMARELO, VERDE } Semaforo;   // 0, 1, 2
// O código fica legível (VERDE em vez de 2) e o compilador ajuda: num
// switch sobre um enum, ele avisa quando você esquece de tratar um valor.
// Isso é valioso quando alguém acrescenta um valor novo anos depois.
//
// TAREFA: 1) conserte proximo: VERMELHO -> VERDE -> AMARELO -> VERMELHO;
//         2) implemente nome: devolve "vermelho", "amarelo" ou "verde".
// DICA: O erro de compilação diz qual valor do enum ficou sem case.
// DICA: nome: um switch com um return "texto"; em cada case.
#include <assert.h>
#include <string.h>

typedef enum { VERMELHO, AMARELO, VERDE } Semaforo;

Semaforo proximo(Semaforo s) {
    switch (s) {
    case VERMELHO:
        return VERDE;
    case VERDE:
        return AMARELO;
    case AMARELO:
        return VERMELHO;
    }
    return s;
}

const char *nome(Semaforo s) {
    switch (s) {
    case VERMELHO:
        return "vermelho";
    case AMARELO:
        return "amarelo";
    case VERDE:
        return "verde";
    }
    return "?";
}

int main(void) {
    assert(VERMELHO == 0 && AMARELO == 1 && VERDE == 2);

    assert(proximo(VERMELHO) == VERDE);
    assert(proximo(VERDE) == AMARELO);
    assert(proximo(AMARELO) == VERMELHO);

    assert(strcmp(nome(VERMELHO), "vermelho") == 0);
    assert(strcmp(nome(AMARELO), "amarelo") == 0);
    assert(strcmp(nome(VERDE), "verde") == 0);
    return 0;
}
