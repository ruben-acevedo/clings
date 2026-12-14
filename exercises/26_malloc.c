// I AM NOT DONE
// 26 - Dynamic memory: malloc and free
//
// Local variables live on the STACK: they vanish when the function returns and have
// a fixed size. When memory must outlive the function, or the size
// is only known while the program is running, we ask for memory from the HEAP:
//   int *v = malloc(n * sizeof *v);   // room for n ints (not initialized!)
//   if (v == NULL) { ...out of memory... }
//   ...
//   free(v);                          // gives the memory back
// The golden rule: every malloc needs exactly one free. Forgetting the
// free is a "leak": the program keeps growing until it crashes.
// The exercises run with a leak detector.
//
// TASK: the program works, but it leaks memory. Fix it.
// HINT: Whoever called make_squares became the owner of the memory: main must free(v) after using it.
#include <assert.h>
#include <stdlib.h>

int *make_squares(int n) {
    int *v = malloc(n * sizeof *v);
    assert(v != NULL);
    for (int i = 0; i < n; i++)
        v[i] = i * i;
    return v;
}

int main(void) {
    int *v = make_squares(4);
    assert(v[3] == 9);
    return 0;
}
