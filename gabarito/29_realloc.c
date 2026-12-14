// 29 - realloc e o vetor que cresce
//
// realloc(p, novo_tamanho) muda o tamanho de um bloco do heap, preservando
// o conteúdo. Detalhes importantes:
//   - o bloco pode MUDAR DE ENDEREÇO: use sempre o ponteiro devolvido;
//   - se falhar, devolve NULL e o bloco antigo continua valendo. Por isso
//     nunca escreva p = realloc(p, n): em caso de falha você perde o bloco.
//     Use um ponteiro temporário;
//   - realloc(NULL, n) funciona como malloc(n).
//
// Com isso se constrói o "vetor dinâmico", a estrutura de dados mais usada
// que existe: um array que cresce sozinho. tam = quantos elementos há;
// cap = quantos cabem no bloco atual. Quando enche, DOBRA a capacidade
// (dobrar, em vez de crescer de 1 em 1, mantém o custo médio baixo).
//
// TAREFA: implemente vetor_adiciona e vetor_libera.
// DICA: adiciona: se v->tam == v->cap, calcule nova = (cap == 0 ? 4 : cap * 2), faça int *p = realloc(v->dados, nova * sizeof *p), confira NULL, atualize dados e cap. Depois: v->dados[v->tam++] = x;
// DICA: libera: free(v->dados) e volte dados para NULL, tam e cap para 0.
#include <assert.h>
#include <stdlib.h>

typedef struct {
    int *dados;
    size_t tam;
    size_t cap;
} Vetor;

void vetor_inicia(Vetor *v) {
    v->dados = NULL;
    v->tam = 0;
    v->cap = 0;
}

// Acrescenta x ao fim, crescendo se preciso.
void vetor_adiciona(Vetor *v, int x) {
    if (v->tam == v->cap) {
        size_t nova = v->cap == 0 ? 4 : v->cap * 2;
        int *p = realloc(v->dados, nova * sizeof *p);
        assert(p != NULL);
        v->dados = p;
        v->cap = nova;
    }
    v->dados[v->tam++] = x;
}

// Libera a memória e deixa o vetor vazio (pronto para ser reusado).
void vetor_libera(Vetor *v) {
    free(v->dados);
    vetor_inicia(v);
}

int main(void) {
    Vetor v;
    vetor_inicia(&v);
    for (int i = 0; i < 1000; i++)
        vetor_adiciona(&v, i * 2);

    assert(v.tam == 1000);
    assert(v.cap >= v.tam);
    assert(v.dados[0] == 0 && v.dados[999] == 1998);

    vetor_libera(&v);
    assert(v.dados == NULL && v.tam == 0 && v.cap == 0);
    return 0;
}
