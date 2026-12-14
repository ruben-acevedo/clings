// 04 - Functions
//
// A function has a return type, a name and parameters:
//   int twice(int n) { return n * 2; }
//
// The compiler reads the file from top to bottom: a function must be
// known BEFORE it is called. Either you define it above its caller, or you
// write a "prototype" (just the signature, with ';') at the top:
//   int twice(int n);
//
// TASK: 1) make main see the square function;
//       2) write the average function, which takes two doubles and returns their average.
// HINT: Add the prototypes above main: int square(int n); and the one for average.
#include <assert.h>

int square(int n);
double average(double a, double b);

int main(void) {
    assert(square(4) == 16);
    assert(average(1.0, 2.0) == 1.5);
    assert(average(10.0, 0.0) == 5.0);
    return 0;
}

int square(int n) {
    return n * n;
}

double average(double a, double b) {
    return (a + b) / 2;
}
