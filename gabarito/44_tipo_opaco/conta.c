// Implementação do módulo conta. Só aqui os campos são visíveis.
#include "conta.h"

#include <stdlib.h>
#include <string.h>

struct Conta {
    char *titular; // cópia alocada com malloc
    long saldo;    // em centavos; nunca negativo
};

Conta *conta_cria(const char *titular) {
    Conta *c = malloc(sizeof *c);
    if (c == NULL)
        return NULL;
    c->titular = malloc(strlen(titular) + 1);
    if (c->titular == NULL) {
        free(c);
        return NULL;
    }
    strcpy(c->titular, titular);
    c->saldo = 0;
    return c;
}

void conta_destroi(Conta *c) {
    if (c == NULL)
        return;
    free(c->titular);
    free(c);
}

int conta_deposita(Conta *c, long centavos) {
    if (centavos <= 0)
        return 0;
    c->saldo += centavos;
    return 1;
}

int conta_saca(Conta *c, long centavos) {
    if (centavos <= 0 || centavos > c->saldo)
        return 0;
    c->saldo -= centavos;
    return 1;
}

long conta_saldo(const Conta *c) {
    return c->saldo;
}

const char *conta_titular(const Conta *c) {
    return c->titular;
}
