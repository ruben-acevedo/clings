// 30 - Dynamic matrix
//
// A matrix whose size is only known at run time can be an
// "array of pointers": a block with one pointer per row, and each row
// in its own block. The type is int ** (pointer to pointer to int), and
// m[i][j] works as usual.
//
// calloc(count, size_of_each) allocates like malloc, but also ZEROES the memory.
//
// Freeing requires the reverse order of creation: first each row, then the
// block of pointers. If you free(m) first, you lose the path to the rows.
//
// TASK: implement the two functions. The matrix must start zeroed.
// HINT: create: int **m = malloc(rows * sizeof *m); then, for each i, m[i] = calloc(cols, sizeof **m);
// HINT: free: a for with free(m[i]) and, at the end, free(m).
#include <assert.h>
#include <stdlib.h>

int **matrix_create(int rows, int cols) {
    int **m = malloc(rows * sizeof *m);
    assert(m != NULL);
    for (int i = 0; i < rows; i++) {
        m[i] = calloc(cols, sizeof **m);
        assert(m[i] != NULL);
    }
    return m;
}

void matrix_free(int **m, int rows) {
    for (int i = 0; i < rows; i++)
        free(m[i]);
    free(m);
}

int main(void) {
    int **m = matrix_create(3, 4);
    assert(m != NULL);
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 4; j++)
            assert(m[i][j] == 0);

    m[2][3] = 7;
    m[0][0] = 1;
    assert(m[2][3] == 7 && m[0][0] == 1 && m[1][3] == 0);

    matrix_free(m, 3);
    return 0;
}
