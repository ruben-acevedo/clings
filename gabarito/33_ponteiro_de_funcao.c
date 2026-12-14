// 33 - Ponteiros de função
//
// Funções também têm endereço, e dá para guardá-lo numa variável:
//   int (*f)(int) = dobro;   // f aponta para uma função que recebe int e devolve int
//   f(21);                   // chama dobro(21)
// Os parênteses em (*f) são obrigatórios. Com typedef fica mais legível:
//   typedef int (*Operacao)(int, int);
// Isso permite passar COMPORTAMENTO como parâmetro: a mesma função de
// percorrer um array serve para qualquer operação. É a base de callbacks,
// tabelas de comandos, plugins...
//
// TAREFA: 1) aplica: substitui cada v[i] por f(v[i]);
//         2) conta_se: quantos elementos fazem pred devolver verdadeiro;
//         3) escolhe: devolve a função de '+', '-' ou '*'; NULL para o resto.
// DICA: aplica: v[i] = f(v[i]);    conta_se: if (pred(v[i])) total++;
// DICA: escolhe: um switch (op) com return soma; return subtrai; ... O nome da função, sem parênteses, é o endereço dela.
#include <assert.h>
#include <stddef.h>

int dobro(int x) { return x * 2; }
int eh_par(int x) { return x % 2 == 0; }
int soma(int a, int b) { return a + b; }
int subtrai(int a, int b) { return a - b; }
int multiplica(int a, int b) { return a * b; }

typedef int (*Operacao)(int, int);

void aplica(int *v, int n, int (*f)(int)) {
    for (int i = 0; i < n; i++)
        v[i] = f(v[i]);
}

int conta_se(const int *v, int n, int (*pred)(int)) {
    int total = 0;
    for (int i = 0; i < n; i++)
        if (pred(v[i]))
            total++;
    return total;
}

Operacao escolhe(char op) {
    switch (op) {
    case '+':
        return soma;
    case '-':
        return subtrai;
    case '*':
        return multiplica;
    default:
        return NULL;
    }
}

int main(void) {
    int v[4] = {1, 2, 3, 4};
    assert(conta_se(v, 4, eh_par) == 2);
    aplica(v, 4, dobro);
    assert(v[0] == 2 && v[1] == 4 && v[2] == 6 && v[3] == 8);
    assert(conta_se(v, 4, eh_par) == 4);

    assert(escolhe('+') != NULL && escolhe('+')(6, 3) == 9);
    assert(escolhe('-') != NULL && escolhe('-')(6, 3) == 3);
    assert(escolhe('*') != NULL && escolhe('*')(6, 3) == 18);
    assert(escolhe('?') == NULL);
    return 0;
}
