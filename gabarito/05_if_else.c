// 05 - Decisões: if / else
//
// Comparação: ==  !=  <  <=  >  >=      Lógicos: && (e)  || (ou)  ! (não)
// Em C não existe tipo "booleano" obrigatório: 0 é falso, qualquer outro
// valor é verdadeiro.
//
// Armadilha clássica: = atribui, == compara. "if (x = 0)" atribui 0 a x e
// depois testa o resultado (sempre falso!).
//
// TAREFA: 1) implemente conceito: nota >= 90 dá 'A', >= 70 dá 'B',
//            >= 50 dá 'C', o resto dá 'D';
//         2) conserte bissexto: um ano é bissexto se é divisível por 4 e não
//            por 100, ou se é divisível por 400.
// DICA: Use if / else if / else em conceito, testando da maior nota para a menor.
// DICA: (ano % 4 == 0 && ano % 100 != 0) || ano % 400 == 0
#include <assert.h>

char conceito(int nota) {
    if (nota >= 90)
        return 'A';
    else if (nota >= 70)
        return 'B';
    else if (nota >= 50)
        return 'C';
    else
        return 'D';
}

int bissexto(int ano) {
    return (ano % 4 == 0 && ano % 100 != 0) || ano % 400 == 0;
}

int main(void) {
    assert(conceito(95) == 'A');
    assert(conceito(90) == 'A');
    assert(conceito(75) == 'B');
    assert(conceito(50) == 'C');
    assert(conceito(12) == 'D');

    assert(bissexto(2024));
    assert(!bissexto(2023));
    assert(!bissexto(1900));
    assert(bissexto(2000));
    return 0;
}
