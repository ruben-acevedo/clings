// 47 - Tabela hash (dicionário)
//
// Como achar o valor de uma chave (um texto) sem percorrer tudo? Uma
// FUNÇÃO HASH transforma a chave num número; o resto da divisão desse
// número pelo total de "baldes" diz em qual balde ela mora:
//   indice = hash(chave) % BALDES
// Chaves diferentes podem cair no mesmo balde (colisão), então cada balde
// é uma lista ligada de pares chave/valor. Busca, inserção e remoção olham
// só para UM balde, por isso são rápidas mesmo com milhões de itens. É a
// estrutura por trás dos dicionários/objetos/maps de toda linguagem.
// (Uma tabela de verdade aumenta o número de baldes quando enche; aqui ele
// é fixo e pequeno de propósito, para forçar colisões no teste.)
//
// A tabela guarda uma CÓPIA de cada chave: quem chamou pode liberar ou
// alterar a string dele quando quiser.
//
// TAREFA: implemente mapa_poe, mapa_pega, mapa_remove e mapa_libera.
// DICA: Em todas, comece por achar o balde: m->baldes[hash(chave) % BALDES], e percorra a lista comparando com strcmp.
// DICA: poe: se a chave já existe, só troque o valor. Senão crie um Par (com cópia da chave: malloc + strcpy), ponha no começo da lista do balde e some 1 em m->tam.
// DICA: remove: use a técnica do ponteiro para ponteiro do exercício 32 (Par **p = &m->baldes[i]). Libere a chave E o par.
// DICA: libera: para cada balde, percorra liberando chave e par (guarde o prox antes); zere o balde e o tam.
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { BALDES = 16 };

typedef struct Par {
    char *chave;
    int valor;
    struct Par *prox;
} Par;

typedef struct {
    Par *baldes[BALDES];
    size_t tam; // quantas chaves há
} Mapa;

// Hash "djb2": simples e espalha bem textos curtos.
unsigned long hash(const char *s) {
    unsigned long h = 5381;
    for (; *s != '\0'; s++)
        h = h * 33 + (unsigned char)*s;
    return h;
}

void mapa_inicia(Mapa *m) {
    memset(m, 0, sizeof *m); // todos os baldes NULL, tam 0
}

// Insere a chave ou atualiza o valor se ela já existe. Devolve 1, ou 0 se faltar memória.
int mapa_poe(Mapa *m, const char *chave, int valor) {
    Par **balde = &m->baldes[hash(chave) % BALDES];
    for (Par *p = *balde; p != NULL; p = p->prox) {
        if (strcmp(p->chave, chave) == 0) {
            p->valor = valor;
            return 1;
        }
    }
    Par *novo = malloc(sizeof *novo);
    if (novo == NULL)
        return 0;
    novo->chave = malloc(strlen(chave) + 1);
    if (novo->chave == NULL) {
        free(novo);
        return 0;
    }
    strcpy(novo->chave, chave);
    novo->valor = valor;
    novo->prox = *balde;
    *balde = novo;
    m->tam++;
    return 1;
}

// Se a chave existe, grava o valor em *valor e devolve 1. Senão devolve 0.
int mapa_pega(const Mapa *m, const char *chave, int *valor) {
    for (const Par *p = m->baldes[hash(chave) % BALDES]; p != NULL; p = p->prox) {
        if (strcmp(p->chave, chave) == 0) {
            *valor = p->valor;
            return 1;
        }
    }
    return 0;
}

// Remove a chave. Devolve 1 se removeu, 0 se ela não existia.
int mapa_remove(Mapa *m, const char *chave) {
    for (Par **p = &m->baldes[hash(chave) % BALDES]; *p != NULL; p = &(*p)->prox) {
        if (strcmp((*p)->chave, chave) == 0) {
            Par *morto = *p;
            *p = morto->prox;
            free(morto->chave);
            free(morto);
            m->tam--;
            return 1;
        }
    }
    return 0;
}

// Libera tudo e deixa o mapa vazio.
void mapa_libera(Mapa *m) {
    for (int i = 0; i < BALDES; i++) {
        Par *p = m->baldes[i];
        while (p != NULL) {
            Par *prox = p->prox;
            free(p->chave);
            free(p);
            p = prox;
        }
    }
    mapa_inicia(m);
}

int main(void) {
    Mapa m;
    mapa_inicia(&m);
    int v = 0;

    assert(!mapa_pega(&m, "nada", &v));

    char chave[16];
    for (int i = 0; i < 200; i++) {
        snprintf(chave, sizeof chave, "k%d", i);
        assert(mapa_poe(&m, chave, i * i)); // "chave" é reusada: o mapa tem que copiar
    }
    assert(m.tam == 200);

    for (int i = 0; i < 200; i++) {
        snprintf(chave, sizeof chave, "k%d", i);
        assert(mapa_pega(&m, chave, &v) && v == i * i);
    }

    assert(mapa_poe(&m, "k7", -1)); // atualiza, não duplica
    assert(m.tam == 200);
    assert(mapa_pega(&m, "k7", &v) && v == -1);

    for (int i = 0; i < 200; i += 2) {
        snprintf(chave, sizeof chave, "k%d", i);
        assert(mapa_remove(&m, chave));
    }
    assert(!mapa_remove(&m, "k0")); // já foi
    assert(m.tam == 100);
    assert(!mapa_pega(&m, "k10", &v));
    assert(mapa_pega(&m, "k11", &v) && v == 121);

    mapa_libera(&m);
    assert(m.tam == 0);
    assert(!mapa_pega(&m, "k11", &v));
    return 0;
}
