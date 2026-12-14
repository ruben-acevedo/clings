// I AM NOT DONE
// 03 - Integer division, real division and remainder
//
// Between two ints, division throws away the fractional part: 7 / 2 gives 3.
// If at least one operand is a double, the division is real: 7.0 / 2 gives 3.5.
// To convert a variable on the spot, use a "cast": (double)sum.
// The % operator gives the remainder of integer division: 7 % 2 is 1.
//
// TASK: fix the three calculations (without changing the asserts).
// HINT: In "double m = 7 / 2" the integer division happens BEFORE it becomes a double.
// HINT: (double)sum / count converts sum first; then the division is real.
#include <assert.h>

int main(void) {
    double average = 7 / 2;
    assert(average == 3.5);

    int sum = 17, count = 4;
    double average2 = sum / count;
    assert(average2 == 4.25);

    int rem = 17 / 5; // should be the remainder of dividing 17 by 5
    assert(rem == 2);
    return 0;
}
