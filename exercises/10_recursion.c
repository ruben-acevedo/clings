// I AM NOT DONE
// 10 - Recursion
//
// A function can call itself. Every recursion needs:
//   1) a BASE CASE, which answers directly and ends the calls;
//   2) a step that calls the function with a SMALLER problem.
// Without a base case, the calls pile up until the stack memory runs out
// ("stack overflow").
//
// TASK: 1) fix factorial (the base case is missing);
//       2) implement fib: fib(0) = 0, fib(1) = 1, fib(n) = fib(n-1) + fib(n-2);
//       3) implement gcd (greatest common divisor) with Euclid's
//          algorithm: gcd(a, 0) = a; gcd(a, b) = gcd(b, a % b).
// HINT: factorial: if (n <= 1) return 1;
// HINT: In fib and gcd, first write the base case(s) with if, then the recursive call.
#include <assert.h>

int factorial(int n) {
    return n * factorial(n - 1);
}

int fib(int n) {
    (void)n;
    return -1;
}

int gcd(int a, int b) {
    (void)a;
    (void)b;
    return -1;
}

int main(void) {
    assert(factorial(0) == 1);
    assert(factorial(5) == 120);

    assert(fib(0) == 0 && fib(1) == 1 && fib(2) == 1);
    assert(fib(10) == 55);

    assert(gcd(48, 18) == 6);
    assert(gcd(17, 5) == 1);
    assert(gcd(9, 0) == 9);
    return 0;
}
