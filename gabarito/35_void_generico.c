// 35 - Código genérico com void *
//
// Agora é a sua vez de escrever funções que servem para qualquer tipo,
// como o qsort. As regras do void *:
//   - qualquer ponteiro converte para void * e de volta, sem cast;
//   - não dá para ler *p nem fazer p + 1 num void *: o compilador não sabe
//     o tamanho do elemento. Você recebe o tamanho como parâmetro e
//     trabalha em BYTES, convertendo para unsigned char *;
//   - memcpy(destino, origem, n) copia n bytes de um lugar para outro.
// O i-ésimo elemento de um array genérico fica em (char *)base + i * tam.
//
// TAREFA: 1) troca: troca o conteúdo de a e b, que têm tam bytes cada;
//         2) busca: devolve um ponteiro para o primeiro elemento em que
//            cmp(chave, elemento) == 0, ou NULL.
// DICA: troca: unsigned char *pa = a, *pb = b; e troque byte a byte num for de 0 a tam.
// DICA: busca: unsigned char *p = base; para cada i, elem = p + i * tam; if (cmp(chave, elem) == 0) return elem;
#include <assert.h>
#include <stddef.h>
#include <string.h>

void troca(void *a, void *b, size_t tam) {
    unsigned char *pa = a, *pb = b;
    for (size_t i = 0; i < tam; i++) {
        unsigned char tmp = pa[i];
        pa[i] = pb[i];
        pb[i] = tmp;
    }
}

void *busca(const void *chave, void *base, size_t n, size_t tam,
            int (*cmp)(const void *, const void *)) {
    unsigned char *p = base;
    for (size_t i = 0; i < n; i++) {
        void *elem = p + i * tam;
        if (cmp(chave, elem) == 0)
            return elem;
    }
    return NULL;
}

int cmp_int(const void *a, const void *b) {
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);
}

int cmp_texto(const void *a, const void *b) {
    return strcmp(*(const char *const *)a, *(const char *const *)b);
}

typedef struct {
    int x, y;
} Ponto;

int main(void) {
    int a = 1, b = 2;
    troca(&a, &b, sizeof a);
    assert(a == 2 && b == 1);

    double c = 1.5, d = 2.5;
    troca(&c, &d, sizeof c);
    assert(c == 2.5 && d == 1.5);

    Ponto p = {1, 2}, q = {3, 4};
    troca(&p, &q, sizeof p);
    assert(p.x == 3 && p.y == 4 && q.x == 1 && q.y == 2);

    int v[] = {7, 3, 9, 3};
    int chave = 3;
    assert(busca(&chave, v, 4, sizeof v[0], cmp_int) == &v[1]);
    chave = 8;
    assert(busca(&chave, v, 4, sizeof v[0], cmp_int) == NULL);

    const char *frutas[] = {"uva", "kiwi", "caju"};
    const char *quero = "caju";
    assert(busca(&quero, frutas, 3, sizeof frutas[0], cmp_texto) == &frutas[2]);
    return 0;
}
