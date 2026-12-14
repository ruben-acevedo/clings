// 05 - Decisions: if / else
//
// Comparison: ==  !=  <  <=  >  >=      Logical: && (and)  || (or)  ! (not)
// C has no mandatory "boolean" type: 0 is false, any other
// value is true.
//
// Classic trap: = assigns, == compares. "if (x = 0)" assigns 0 to x and
// then tests the result (always false!).
//
// TASK: 1) implement grade: score >= 90 gives 'A', >= 70 gives 'B',
//          >= 50 gives 'C', anything else gives 'D';
//       2) fix is_leap: a year is a leap year if it is divisible by 4 and not
//          by 100, or if it is divisible by 400.
// HINT: Use if / else if / else in grade, testing from the highest score to the lowest.
// HINT: (year % 4 == 0 && year % 100 != 0) || year % 400 == 0
#include <assert.h>

char grade(int score) {
    if (score >= 90)
        return 'A';
    else if (score >= 70)
        return 'B';
    else if (score >= 50)
        return 'C';
    else
        return 'D';
}

int is_leap(int year) {
    return (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
}

int main(void) {
    assert(grade(95) == 'A');
    assert(grade(90) == 'A');
    assert(grade(75) == 'B');
    assert(grade(50) == 'C');
    assert(grade(12) == 'D');

    assert(is_leap(2024));
    assert(!is_leap(2023));
    assert(!is_leap(1900));
    assert(is_leap(2000));
    return 0;
}
