// 20 - Matrizes (arrays de duas dimensões)
//
//   int m[3][3] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
// m[i][j] é o elemento da linha i, coluna j. Na memória é tudo contíguo,
// linha após linha. Ao passar para uma função, só a primeira dimensão pode
// ser omitida: o compilador precisa do tamanho da linha para achar m[i][j].
//
// "#define N 3" manda o compilador trocar N por 3 antes de compilar. É o
// jeito tradicional de dar nome a constantes (mais sobre isso no exercício 36).
//
// TAREFA: 1) implemente traco: a soma da diagonal principal (m[0][0] + m[1][1] + ...);
//         2) conserte transpoe: deve trocar m[i][j] com m[j][i], mas do
//            jeito que está a matriz volta a ser a mesma.
// DICA: transpoe troca cada par DUAS vezes (uma em (i,j), outra em (j,i)), desfazendo o trabalho.
// DICA: Percorra só acima da diagonal: comece j em i + 1.
#include <assert.h>

#define N 3

int traco(int m[N][N]) {
    int total = 0;
    for (int i = 0; i < N; i++)
        total += m[i][i];
    return total;
}

void transpoe(int m[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = i + 1; j < N; j++) {
            int tmp = m[i][j];
            m[i][j] = m[j][i];
            m[j][i] = tmp;
        }
    }
}

int main(void) {
    int m[N][N] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    assert(traco(m) == 15);

    transpoe(m);
    assert(m[0][1] == 4 && m[1][0] == 2);
    assert(m[0][2] == 7 && m[2][0] == 3);
    assert(m[1][2] == 8 && m[2][1] == 6);
    assert(traco(m) == 15);
    return 0;
}
