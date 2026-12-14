// 30 - Matriz dinâmica
//
// Uma matriz cujo tamanho só é conhecido em tempo de execução pode ser um
// "array de ponteiros": um bloco com um ponteiro por linha, e cada linha
// num bloco próprio. O tipo é int ** (ponteiro para ponteiro para int), e
// m[i][j] funciona normalmente.
//
// calloc(quantos, tamanho_de_cada) aloca como malloc, mas já ZERA a memória.
//
// Liberar exige a ordem inversa da criação: primeiro cada linha, depois o
// bloco de ponteiros. Se der free(m) primeiro, você perde o caminho até as linhas.
//
// TAREFA: implemente as duas funções. A matriz deve nascer zerada.
// DICA: cria: int **m = malloc(linhas * sizeof *m); depois, para cada i, m[i] = calloc(colunas, sizeof **m);
// DICA: libera: for com free(m[i]) e, no fim, free(m).
#include <assert.h>
#include <stdlib.h>

int **matriz_cria(int linhas, int colunas) {
    int **m = malloc(linhas * sizeof *m);
    assert(m != NULL);
    for (int i = 0; i < linhas; i++) {
        m[i] = calloc(colunas, sizeof **m);
        assert(m[i] != NULL);
    }
    return m;
}

void matriz_libera(int **m, int linhas) {
    for (int i = 0; i < linhas; i++)
        free(m[i]);
    free(m);
}

int main(void) {
    int **m = matriz_cria(3, 4);
    assert(m != NULL);
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 4; j++)
            assert(m[i][j] == 0);

    m[2][3] = 7;
    m[0][0] = 1;
    assert(m[2][3] == 7 && m[0][0] == 1 && m[1][3] == 0);

    matriz_libera(m, 3);
    return 0;
}
