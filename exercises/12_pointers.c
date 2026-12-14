// I AM NOT DONE
// 12 - Pointers
//
// Every variable lives at some address in memory. A POINTER is a
// variable that stores an address.
//   int x = 10;
//   int *p = &x;   // &x = "address of x". p points to x.
//   *p = 20;       // *p = "whatever is at the address stored in p". Now x is 20.
// The * plays two roles: in a declaration (int *p) it says "p is a pointer
// to int"; in an expression (*p) it accesses the pointed-to value.
// A pointer that points to nothing should be NULL. Accessing *p when p is
// null or invalid crashes the program.
//
// TASK: 1) fix the initialization of p;
//       2) make q point to y and, using only q, add 41 to y.
// HINT: p must store the ADDRESS of x, not its value: use &x.
// HINT: q = &y;  then  *q = *q + 41;  (or *q += 41;)
#include <assert.h>

int main(void) {
    int x = 10;
    int *p = x;
    *p = 20;
    assert(x == 20);

    int y = 1;
    int *q = &x;
    // write here

    assert(q == &y);
    assert(y == 42);
    assert(x == 20);
    return 0;
}
