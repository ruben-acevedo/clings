// I AM NOT DONE
// 11 - Scope and lifetime
//
// LOCAL variable: it is born when the function is called and dies when it
// returns. On every call it starts from scratch.
// "static" local variable: it is created only once and KEEPS its value between
// calls.
// GLOBAL variable (declared outside the functions): lives for the whole program and
// is visible in the entire file. Use sparingly: any function can change it.
// A local with the same name as a global "hides" the global (shadowing).
//
// TASK: 1) next_id must return 1, 2, 3... on each call;
//       2) accumulate must add v to the global variable total.
// HINT: In next_id, declare id as static int.
// HINT: In accumulate, the line "int total = 0;" creates ANOTHER variable that hides the global. Delete it.
#include <assert.h>

int total = 0;

int next_id(void) {
    int id = 0;
    id++;
    return id;
}

void accumulate(int v) {
    int total = 0;
    total += v;
}

int main(void) {
    assert(next_id() == 1);
    assert(next_id() == 2);
    assert(next_id() == 3);

    accumulate(5);
    accumulate(7);
    assert(total == 12);
    return 0;
}
