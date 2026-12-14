// Implementação do módulo conta. Só aqui os campos são visíveis.
#include "conta.h"

#include <stdlib.h>
#include <string.h>

struct Conta {
    char *titular; // cópia alocada com malloc
    long saldo;    // em centavos; nunca negativo
};

Conta *conta_cria(const char *titular) {
    (void)titular;
    return NULL;
}

void conta_destroi(Conta *c) {
    (void)c;
}

int conta_deposita(Conta *c, long centavos) {
    (void)c;
    (void)centavos;
    return 0;
}

int conta_saca(Conta *c, long centavos) {
    (void)c;
    (void)centavos;
    return 0;
}

long conta_saldo(const Conta *c) {
    (void)c;
    return 0;
}

const char *conta_titular(const Conta *c) {
    (void)c;
    return "";
}
