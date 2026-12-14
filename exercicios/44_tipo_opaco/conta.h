// Interface do módulo conta. Valores em centavos.
#ifndef CONTA_H
#define CONTA_H

typedef struct Conta Conta; // tipo opaco: os campos ficam em conta.c

// Cria uma conta com saldo zero, guardando uma CÓPIA de titular.
// Devolve NULL se faltar memória. Libere com conta_destroi.
Conta *conta_cria(const char *titular);

// Libera a conta. Aceita NULL.
void conta_destroi(Conta *c);

// Deposita. Devolve 1, ou 0 se centavos <= 0 (o saldo não muda).
int conta_deposita(Conta *c, long centavos);

// Saca. Devolve 1, ou 0 se centavos <= 0 ou maior que o saldo (o saldo não muda).
int conta_saca(Conta *c, long centavos);

long conta_saldo(const Conta *c);

// O ponteiro devolvido vale enquanto a conta existir. Não libere.
const char *conta_titular(const Conta *c);

#endif
