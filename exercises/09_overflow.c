// I AM NOT DONE
// 09 - Type limits and overflow
//
// Each type has a fixed size. An int usually has 32 bits: it goes from
// INT_MIN (-2147483648) to INT_MAX (2147483647), defined in <limits.h>.
// long long has at least 64 bits (up to about 9 quintillion).
//
// Going past the limit of a SIGNED integer is "undefined behavior":
// the C standard does not say what happens, and the program may do
// anything. The exercises run with a detector (UBSan) that aborts in those cases.
// UNSIGNED integers wrap around: 255 + 1 in an unsigned char is 0.
//
// TASK: 1) factorial overflows for large n: use a bigger type for the calculation;
//       2) sum_fits must tell whether a + b fits in an int WITHOUT making the
//          sum overflow (a and b are >= 0).
// HINT: In factorial, the variable r is an int. Change its type.
// HINT: a + b <= INT_MAX is the same as a <= INT_MAX - b, and this calculation does not overflow.
#include <assert.h>
#include <limits.h>

long long factorial(int n) {
    int r = 1;
    for (int i = 2; i <= n; i++)
        r *= i;
    return r;
}

int sum_fits(int a, int b) {
    int sum = a + b;
    return sum >= 0;
}

int main(void) {
    unsigned char u = 255;
    u++; // unsigned: wraps around, no error
    assert(u == 0);

    assert(factorial(5) == 120);
    assert(factorial(15) == 1307674368000LL);

    assert(sum_fits(1, 2));
    assert(sum_fits(INT_MAX - 1, 1));
    assert(!sum_fits(INT_MAX, 1));
    return 0;
}
