// EU AINDA NAO TERMINEI
// 44 - Tipos opacos (encapsulamento em C)
//
// No exercício anterior, a struct Pilha estava no .h: qualquer arquivo
// podia mexer direto em p.topo e quebrar a pilha.
//
// Para ESCONDER os campos, o cabeçalho declara apenas que o tipo existe:
//   typedef struct Conta Conta;      // "existe uma struct Conta" e só
// e a definição completa fica dentro de conta.c. Os outros arquivos só
// conseguem ter PONTEIROS para Conta e usá-los através das funções do
// módulo. Não enxergam os campos nem sabem o tamanho (por isso não podem
// criar uma Conta na pilha: o módulo oferece conta_cria e conta_destroi).
//
// Ganhos: as regras do tipo (aqui: saldo nunca negativo) ficam garantidas
// num lugar só, e a struct pode mudar por dentro sem quebrar quem usa.
// É assim que funciona o FILE da biblioteca padrão.
//
// TAREFA: 1) este arquivo tenta mexer direto no saldo. Isso não compila,
//            e é exatamente essa a ideia. Troque por uma chamada à função certa;
//         2) implemente as funções em conta.c (o contrato está em conta.h).
// DICA: Troque a linha "c->saldo = 5000;" por assert(conta_deposita(c, 5000));
// DICA: conta_cria: malloc da struct E de uma cópia do nome (strlen + 1). Se a segunda alocação falhar, libere a primeira.
// DICA: conta_destroi libera as duas coisas, na ordem inversa. Aceite NULL sem fazer nada.
#include <assert.h>
#include <string.h>

#include "conta.h"

int main(void) {
    char nome[] = "Ana";
    Conta *c = conta_cria(nome);
    assert(c != NULL);
    nome[0] = 'X'; // a conta guardou uma cópia própria do nome
    assert(strcmp(conta_titular(c), "Ana") == 0);
    assert(conta_saldo(c) == 0);

    c->saldo = 5000;
    assert(conta_saldo(c) == 5000);

    assert(!conta_deposita(c, 0));
    assert(!conta_deposita(c, -100));

    assert(conta_saca(c, 1500));
    assert(conta_saldo(c) == 3500);
    assert(!conta_saca(c, 4000)); // saldo insuficiente
    assert(!conta_saca(c, -1));
    assert(conta_saldo(c) == 3500);
    assert(conta_saca(c, 3500));
    assert(conta_saldo(c) == 0);

    conta_destroi(c);
    conta_destroi(NULL); // permitido, não faz nada
    return 0;
}
