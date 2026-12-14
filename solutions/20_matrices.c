// 20 - Matrices (two-dimensional arrays)
//
//   int m[3][3] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
// m[i][j] is the element at row i, column j. In memory it is all contiguous,
// row after row. When passing it to a function, only the first dimension may
// be omitted: the compiler needs the row size to find m[i][j].
//
// "#define N 3" tells the compiler to replace N with 3 before compiling. It is the
// traditional way of naming constants (more on this in exercise 36).
//
// TASK: 1) implement trace: the sum of the main diagonal (m[0][0] + m[1][1] + ...);
//       2) fix transpose: it should swap m[i][j] with m[j][i], but the
//          way it is now the matrix ends up the same as before.
// HINT: transpose swaps each pair TWICE (once at (i,j), again at (j,i)), undoing the work.
// HINT: Walk only above the diagonal: start j at i + 1.
#include <assert.h>

#define N 3

int trace(int m[N][N]) {
    int total = 0;
    for (int i = 0; i < N; i++)
        total += m[i][i];
    return total;
}

void transpose(int m[N][N]) {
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
    assert(trace(m) == 15);

    transpose(m);
    assert(m[0][1] == 4 && m[1][0] == 2);
    assert(m[0][2] == 7 && m[2][0] == 3);
    assert(m[1][2] == 8 && m[2][1] == 6);
    assert(trace(m) == 15);
    return 0;
}
