// I AM NOT DONE
// 13 - Pointers as parameters
//
// C passes arguments BY VALUE: the function receives COPIES. Changing the copy does not
// change the caller's variable. For a function to change a variable from
// outside, it must receive the ADDRESS of that variable (a pointer).
// The same trick lets a function "return" more than one result: it writes
// the answers to the addresses it received ("output parameters").
//
// TASK: 1) fix swap so that it really swaps the values of a and b
//          (change the call in main too);
//       2) implement divide, which stores the quotient and the remainder of a / b.
// HINT: void swap(int *a, int *b), using *a and *b inside. Call it with swap(&a, &b).
// HINT: In divide: *quotient = a / b;  *remainder = a % b;
#include <assert.h>

void swap(int a, int b) {
    int tmp = a;
    a = b;
    b = tmp;
}

void divide(int a, int b, int *quotient, int *remainder) {
    (void)a;
    (void)b;
    (void)quotient;
    (void)remainder;
}

int main(void) {
    int a = 1, b = 2;
    swap(a, b);
    assert(a == 2 && b == 1);

    int q = 0, r = 0;
    divide(17, 5, &q, &r);
    assert(q == 3 && r == 2);
    return 0;
}
