// 07 - switch
//
// switch compares an integer value against several "case" labels. Execution JUMPS to
// the matching case and keeps falling through the following ones until it hits a break.
// Forgetting the break is a classic bug (the compiler here is configured
// to complain about it). Several cases in a row can share the same code.
// "default" catches everything that matched no case.
//
// TASK: fix days_in_month (non-leap year). An invalid month returns 0.
// HINT: End each block with break;
// HINT: List the 31-day months as cases and leave default for the invalid case (days = 0).
#include <assert.h>

int days_in_month(int month) {
    int days;
    switch (month) {
    case 2:
        days = 28;
        break;
    case 4: case 6: case 9: case 11:
        days = 30;
        break;
    case 1: case 3: case 5: case 7: case 8: case 10: case 12:
        days = 31;
        break;
    default:
        days = 0;
        break;
    }
    return days;
}

int main(void) {
    assert(days_in_month(2) == 28);
    assert(days_in_month(4) == 30);
    assert(days_in_month(11) == 30);
    assert(days_in_month(1) == 31);
    assert(days_in_month(12) == 31);
    assert(days_in_month(0) == 0);
    assert(days_in_month(13) == 0);
    return 0;
}
