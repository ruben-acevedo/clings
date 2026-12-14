// 22 - typedef e arrays de structs
//
// typedef dá um apelido a um tipo. É muito usado para não repetir "struct":
//   typedef struct { char nome[32]; int idade; } Pessoa;
//   Pessoa p = {"Ana", 31};
// Structs podem conter arrays (como nome acima) e podem formar arrays.
//
// Lembre: passar uma struct para uma função passa uma CÓPIA. Para a função
// alterar a original (ou só para não copiar uma struct grande), passe um ponteiro.
//
// TAREFA: 1) implemente mais_velha: devolve um ponteiro para a pessoa de
//            maior idade, ou NULL se n == 0;
//         2) conserte aniversario: hoje ela altera só uma cópia
//            (mude também a chamada em main).
// DICA: mais_velha: guarde um ponteiro para a melhor até agora (comece em &ps[0]) e compare as idades.
// DICA: void aniversario(Pessoa *p) { p->idade++; } e chame com &turma[2].
#include <assert.h>
#include <stddef.h>
#include <string.h>

typedef struct {
    char nome[32];
    int idade;
} Pessoa;

const Pessoa *mais_velha(const Pessoa *ps, int n) {
    if (n == 0)
        return NULL;
    const Pessoa *melhor = &ps[0];
    for (int i = 1; i < n; i++)
        if (ps[i].idade > melhor->idade)
            melhor = &ps[i];
    return melhor;
}

void aniversario(Pessoa *p) {
    p->idade++;
}

int main(void) {
    Pessoa turma[] = {{"Ana", 31}, {"Bruno", 47}, {"Carla", 25}};

    const Pessoa *v = mais_velha(turma, 3);
    assert(v != NULL && strcmp(v->nome, "Bruno") == 0);
    assert(mais_velha(turma, 0) == NULL);

    aniversario(&turma[2]);
    assert(turma[2].idade == 26);
    return 0;
}
