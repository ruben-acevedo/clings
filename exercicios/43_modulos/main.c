// EU AINDA NAO TERMINEI
// 43 - Programas com vários arquivos
//
// Este exercício é uma PASTA: todos os .c dela são compilados juntos.
// Programas de verdade se dividem em módulos, cada um com dois arquivos:
//   pilha.h  o CABEÇALHO: a interface pública (tipos e protótipos). É o
//            que os outros arquivos enxergam, via #include "pilha.h";
//   pilha.c  a IMPLEMENTAÇÃO: o corpo das funções.
// Cada .c é compilado sozinho; depois o "linker" junta tudo e liga cada
// chamada à função correspondente.
//
// Três regras:
//   1) Todo cabeçalho precisa de uma "guarda de inclusão", para não dar
//      erro de redefinição se for incluído duas vezes (direta ou
//      indiretamente):
//        #ifndef PILHA_H
//        #define PILHA_H
//        ...conteúdo...
//        #endif
//   2) O que os outros arquivos usam tem que estar declarado no .h.
//   3) Função auxiliar, de uso interno do .c, leva "static": fica invisível
//      fora do arquivo (e não colide com nomes de outros módulos).
//
// TAREFA: 1) pilha.h: coloque a guarda de inclusão (este arquivo inclui
//            pilha.h duas vezes: diretamente e através de relatorio.h);
//         2) pilha.h: declare pilha_desempilha;
//         3) pilha.c: implemente pilha_desempilha.
// DICA: Os erros de "conflicting types" / "redefinition" somem com a guarda em pilha.h (veja como relatorio.h faz).
// DICA: O protótipo: int pilha_desempilha(Pilha *p, int *valor);
// DICA: desempilha: se p->topo == 0 devolva 0; senão *valor = p->itens[--p->topo]; e devolva 1.
#include <assert.h>

#include "pilha.h"
#include "relatorio.h"

int main(void) {
    Pilha p;
    pilha_inicia(&p);

    int x = 0;
    assert(!pilha_desempilha(&p, &x)); // vazia

    for (int i = 1; i <= PILHA_MAX; i++)
        assert(pilha_empilha(&p, i * 10));
    assert(!pilha_empilha(&p, 999)); // cheia

    assert(relatorio_soma(&p) == 360);

    assert(pilha_desempilha(&p, &x) && x == 80);
    assert(pilha_desempilha(&p, &x) && x == 70);
    assert(relatorio_soma(&p) == 210);
    return 0;
}
